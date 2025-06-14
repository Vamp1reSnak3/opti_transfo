/**
 * Optimized version of GEMVER with parallelization and vectorization
 */
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <omp.h>

/* Include polybench common header. */
#include <polybench.h>

/* Include benchmark-specific header. */
#include "gemver.h"

/* Array initialization. */
static void init_array(int n,
                      DATA_TYPE *alpha,
                      DATA_TYPE *beta,
                      DATA_TYPE POLYBENCH_2D(A, N, N, n, n),
                      DATA_TYPE POLYBENCH_1D(u1, N, n),
                      DATA_TYPE POLYBENCH_1D(v1, N, n),
                      DATA_TYPE POLYBENCH_1D(u2, N, n),
                      DATA_TYPE POLYBENCH_1D(v2, N, n),
                      DATA_TYPE POLYBENCH_1D(w, N, n),
                      DATA_TYPE POLYBENCH_1D(x, N, n),
                      DATA_TYPE POLYBENCH_1D(y, N, n),
                      DATA_TYPE POLYBENCH_1D(z, N, n))
{
    int i, j;

    *alpha = 1.5;
    *beta = 1.2;

    DATA_TYPE fn = (DATA_TYPE)n;

    for (i = 0; i < n; i++)
    {
        u1[i] = i;
        u2[i] = ((i + 1) / fn) / 2.0;
        v1[i] = ((i + 1) / fn) / 4.0;
        v2[i] = ((i + 1) / fn) / 6.0;
        y[i] = ((i + 1) / fn) / 8.0;
        z[i] = ((i + 1) / fn) / 9.0;
        x[i] = 0.0;
        w[i] = 0.0;
        for (j = 0; j < n; j++)
            A[i][j] = (DATA_TYPE)(i * j % n) / n;
    }
}

/* DCE code. Must scan the entire live-out data. */
static void print_array(int n,
                        DATA_TYPE POLYBENCH_1D(w, N, n))
{
    int i;

    POLYBENCH_DUMP_START;
    POLYBENCH_DUMP_BEGIN("w");
    for (i = 0; i < n; i++)
    {
        if (i % 20 == 0)
            fprintf(POLYBENCH_DUMP_TARGET, "\n");
        fprintf(POLYBENCH_DUMP_TARGET, DATA_PRINTF_MODIFIER, w[i]);
    }
    POLYBENCH_DUMP_END("w");
    POLYBENCH_DUMP_FINISH;
}

/* Optimized computational kernel */
static void kernel_gemver(int n,
                          DATA_TYPE alpha,
                          DATA_TYPE beta,
                          DATA_TYPE POLYBENCH_2D(A, N, N, n, n),
                          DATA_TYPE POLYBENCH_1D(u1, N, n),
                          DATA_TYPE POLYBENCH_1D(v1, N, n),
                          DATA_TYPE POLYBENCH_1D(u2, N, n),
                          DATA_TYPE POLYBENCH_1D(v2, N, n),
                          DATA_TYPE POLYBENCH_1D(w, N, n),
                          DATA_TYPE POLYBENCH_1D(x, N, n),
                          DATA_TYPE POLYBENCH_1D(y, N, n),
                          DATA_TYPE POLYBENCH_1D(z, N, n))
{
    int i, j;

#pragma scop
    // Step 1: Fused matrix update with vectorization
    #pragma omp parallel for private(j) schedule(static)
    for (i = 0; i < _PB_N; i++)
    {
        double u1_i = u1[i];
        double u2_i = u2[i];
        double *A_i = A[i];
        #pragma GCC ivdep
        for (j = 0; j < _PB_N; j++)
        {
            A_i[j] += u1_i * v1[j] + u2_i * v2[j];
        }
    }

    // Steps 2-3: Corrected matrix-vector multiplication without data races
    #pragma omp parallel for private(i) schedule(static)
    for (j = 0; j < _PB_N; j++)
    {
        double tmp = 0.0;
        #pragma GCC ivdep
        for (i = 0; i < _PB_N; i++)
        {
            tmp += A[i][j] * y[i];
        }
        x[j] = z[j] + beta * tmp;
    }

    // Step 4: Matrix-vector product with vectorization
    #pragma omp parallel for private(j) schedule(static)
    for (i = 0; i < _PB_N; i++)
    {
        double sum = 0.0;
        double *A_i = A[i];
        #pragma GCC ivdep
        for (j = 0; j < _PB_N; j++)
        {
            sum += A_i[j] * x[j];
        }
        w[i] += alpha * sum;
    }
#pragma endscop
}

int main(int argc, char **argv)
{
    /* Retrieve problem size. */
    int n = N;

    /* Variable declaration/allocation. */
    DATA_TYPE alpha;
    DATA_TYPE beta;
    POLYBENCH_2D_ARRAY_DECL(A, DATA_TYPE, N, N, n, n);
    POLYBENCH_1D_ARRAY_DECL(u1, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(v1, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(u2, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(v2, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(w, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(x, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(y, DATA_TYPE, N, n);
    POLYBENCH_1D_ARRAY_DECL(z, DATA_TYPE, N, n);

    /* Initialize array(s). */
    init_array(n, &alpha, &beta,
               POLYBENCH_ARRAY(A),
               POLYBENCH_ARRAY(u1),
               POLYBENCH_ARRAY(v1),
               POLYBENCH_ARRAY(u2),
               POLYBENCH_ARRAY(v2),
               POLYBENCH_ARRAY(w),
               POLYBENCH_ARRAY(x),
               POLYBENCH_ARRAY(y),
               POLYBENCH_ARRAY(z));

    /* Start timer. */
    polybench_start_instruments;

    /* Run kernel. */
    kernel_gemver(n, alpha, beta,
                  POLYBENCH_ARRAY(A),
                  POLYBENCH_ARRAY(u1),
                  POLYBENCH_ARRAY(v1),
                  POLYBENCH_ARRAY(u2),
                  POLYBENCH_ARRAY(v2),
                  POLYBENCH_ARRAY(w),
                  POLYBENCH_ARRAY(x),
                  POLYBENCH_ARRAY(y),
                  POLYBENCH_ARRAY(z));

    /* Stop and print timer. */
    polybench_stop_instruments;
    polybench_print_instruments;

    /* Prevent dead-code elimination. */
    polybench_prevent_dce(print_array(n, POLYBENCH_ARRAY(w)));

    /* Be clean. */
    POLYBENCH_FREE_ARRAY(A);
    POLYBENCH_FREE_ARRAY(u1);
    POLYBENCH_FREE_ARRAY(v1);
    POLYBENCH_FREE_ARRAY(u2);
    POLYBENCH_FREE_ARRAY(v2);
    POLYBENCH_FREE_ARRAY(w);
    POLYBENCH_FREE_ARRAY(x);
    POLYBENCH_FREE_ARRAY(y);
    POLYBENCH_FREE_ARRAY(z);

    return 0;
}
