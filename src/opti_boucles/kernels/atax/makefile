build:
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS atax_opti_seq.c -o atax_seq
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS atax.c -o atax
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS atax_opti_omp.c -o atax_omp

run:
	./atax 2> result_original
	./atax_seq 2> result_sequential
	OMP_PLACES=cores OMP_PROC_BIND=true OMP_NUM_THREADS=12 ./atax_omp 2> result_omp
