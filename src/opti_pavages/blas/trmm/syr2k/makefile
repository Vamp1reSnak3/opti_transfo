build:
	gcc -fopt-info-vec -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS syr2k_opti_seq.c -o syr2k_seq
	gcc -fopt-info-vec -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS syr2k.c -o syr2k
	gcc -fopt-info-vec -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS syr2k_opti_omp.c -o syr2k_omp

run:
	./syr2k 2> result_original
	./syr2k_seq 2> result_sequential
	OMP_NUM_THREADS=12 OMP_PLACES=cores OMP_PROC_BIND=true ./syr2k_omp 2> result_omp
