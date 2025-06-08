build:
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemm_opti_seq.c -o gemm_seq
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemm.c -o gemm
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemm_opti_omp.c -o gemm_omp

run:
	./gemm 2> result_original
	./gemm_seq 2> result_sequential
	OMP_PLACES=cores OMP_PROC_BIND=true OMP_NUM_THREADS=12 ./gemm_omp 2> result_omp
