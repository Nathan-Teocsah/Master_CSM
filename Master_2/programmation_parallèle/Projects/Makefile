serial : particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp 
	g++ particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp
	mv a.out cloud.exe


parallel : particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp main_parallel.cpp
	mpic++ -O3 -march=native -o nbody main_parallel.cpp particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp

test_serial :
	./cloud.exe 2000 1100 1e-3 0.02

test0:
	mpirun -np 1 ./nbody 2000 100000 1e-3 0.02
test1:
	mpirun -np 4 ./nbody 2000 100000 1e-3 0.02
test2:
	mpirun --oversubscribe -np 12 ./nbody 2000 1100 1e-3 0.02
test3:
	mpirun --oversubscribe -np 8 ./nbody 20000 10 1e-3 0.02