build:
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS mvt_opti_seq.c -o mvt_seq
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS mvt.c -o mvt
	gcc -O3 -march=native -fopt-info-vec -fopenmp -I ../../../../utilities ../../../../utilities/polybench.c -DPOLYBENCH_TIME -DLARGE_DATASET -DPOLYBENCH_DUMP_ARRAYS mvt_opti_omp.c -o mvt_omp

run:
	./mvt 2> result_original
	./mvt_seq 2> result_sequential
	 OMP_PLACES=cores OMP_PROC_BIND=true OMP_NUM_THREADS=12 ./mvt_omp 2> result_omp
