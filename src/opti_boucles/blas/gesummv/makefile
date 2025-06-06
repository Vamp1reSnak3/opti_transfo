build:
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gesummv_opti_seq.c -o gesummv_seq
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gesummv.c -o gesummv
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS gesummv_opti_omp.c -o gesummv_omp

run:
	./gesummv 2> result_original
	./gesummv_seq 2> result_sequential
	./gesummv_omp 2> result_omp
