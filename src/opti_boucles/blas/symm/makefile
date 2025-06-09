build:
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS symm_opti_seq.c -o symm_seq
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS symm.c -o symm
	gcc -O3 -fopt-info-vec -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS symm_opti_omp.c -o symm_omp

run:
	./symm 2> result_original
	./symm_seq 2> result_sequential
	OMP_PLACES=cores OMP_PROC_BIND=true OMP_NUM_THREADS=12 ./symm_omp 2> result_omp
