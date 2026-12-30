serial : particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp 
	g++ -O3 -o cloud particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp


parallel : particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp main_parallel.cpp
	mpic++ -O3 -march=native -o nbody main_parallel.cpp particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp

validation.exe : particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp main_parallel.cpp
	mpic++ -O3 -march=native -o validation.exe validation.cpp particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp


validation : validation.exe
	mpirun -np 4 ./validation.exe 3000 1000

test_serial :
	./cloud 2000 1100 1e-3 0.02

test0:
	mpirun -np 1 ./nbody 2000 5000 1e-3 0.02
test1:
	mpirun -np 5 ./nbody 2000 5000 1e-3 0.02
test2:
	mpirun --oversubscribe -np 12 ./nbody 2000 1100 1e-3 0.02
test3:
	mpirun --oversubscribe -np 12 ./nbody 20000 10 1e-3 0.02