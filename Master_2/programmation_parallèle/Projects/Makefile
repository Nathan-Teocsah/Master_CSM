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
	
run :
	cloud.exe