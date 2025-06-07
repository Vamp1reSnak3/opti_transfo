build:
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS trmm_opti_seq.c -o trmm_seq
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS trmm.c -o trmm
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS trmm_opti_omp.c -o trmm_omp

run:
	./trmm 2> result_original
	./trmm_seq 2> result_sequential
	./trmm_omp 2> result_omp
