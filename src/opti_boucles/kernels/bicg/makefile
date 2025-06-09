build:
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS bicg_opti_seq.c -o bicg_seq
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS bicg.c -o bicg
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS bicg_opti_omp.c -o bicg_omp
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS bicg_parallel_2.c -o bicg_omp2

run:
	./bicg 2> result_original
	./bicg_seq 2> result_sequential
	OMP_NUM_THREADS=12 OMP_PLACES=cores OMP_PROC_BIND=true ./bicg_omp 2> result_omp
	OMP_NUM_THREADS=12 OMP_PLACES=cores OMP_PROC_BIND=true ./bicg_omp2 2> res_omp