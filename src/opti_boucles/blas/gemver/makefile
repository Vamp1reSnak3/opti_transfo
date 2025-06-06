build:
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemver_opti_seq.c -o gemver_seq
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemver.c -o gemver
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gemver_opti_omp.c -o gemver_omp

run:
	./gemver 2> result_original
	./gemver_seq 2> result_sequential
	./gemver_omp 2> result_omp
