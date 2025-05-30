build:
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS doitgen_opti_seq.c -o doitgen_seq
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS doitgen.c -o doitgen
	gcc -O3 -march=native -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS doitgen_opti_omp.c -o doitgen_omp

run:
	./doitgen 2> result_original
	./doitgen_seq 2> result_sequential
	./doitgen_omp 2> result_omp
