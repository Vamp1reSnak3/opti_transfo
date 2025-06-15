build:
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS 3mm_opti_seq.c -o 3mm_seq
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS 3mm.c -o 3mm
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS 3mm_opti_omp.c -o 3mm_omp

run:
	./3mm 2> result_original
	./3mm_seq 2> result_sequential
	OMP_NUM_THREADS=12 OMP_PLACES=cores OMP_PROC_BIND=true ./3mm_omp 2> result_omp
