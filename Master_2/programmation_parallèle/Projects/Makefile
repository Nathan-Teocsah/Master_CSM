CC = g++

Warning=-Wpedantic -Wextra -Wall -Waddress -Wno-address-of-packed-member \
	-Walloc-zero -Walloca -Warith-conversion \
	-Warray-bounds -Wno-attributes \
	-Wcast-function-type  -Wcast-qual -Wchar-subscripts -Wclobbered \
	-Wcomment \
	-Wno-incompatible-pointer-types -Wimplicit -Wmaybe-uninitialized \
	-Wmain -Wmissing-attributes  -Wmissing-braces \
	-Wmissing-field-initializers  -Wmissing-format-attribute \
	-Wparentheses -Wpointer-arith \
        -Wsizeof-array-div -Wsizeof-pointer-div  -Wsizeof-pointer-memaccess \
        -Wsystem-headers -Wundef -Wuninitialized -Wunused -Wzero-length-bounds


CFFLAGS=""
OPTION=""

opt=""

build : particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp 
	$(CC) particule/particule.cpp pointeur_vect/vect.cpp cloud/cloud.cpp main.cpp -fsanitize=address
	mv a.out cloud.exe


parallel : particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp main_parallel.cpp
	mpic++ -O3 -march=native -o nbody main_parallel.cpp particule/particule.cpp pointeur_vect/vect.cpp parrallel_cloud/parallel_cloud.cpp

run :
	cloud.exe

test0:
	mpirun -np 1 ./nbody 2000 1100 1e-3 0.02
test1:
	mpirun -np 4 ./nbody 2000 1100 1e-3 0.02
test2:
	mpirun --oversubscribe -np 8 ./nbody 2000 1100 1e-3 0.02
test3:
	mpirun --oversubscribe -np 8 ./nbody 20000 10 1e-3 0.02