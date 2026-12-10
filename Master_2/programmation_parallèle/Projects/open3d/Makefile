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


CFFLAGS = -I/usr/include/eigen3
OPTION = -lOpen3D $(Warning)

opt=""

build : ../particule/particule.cpp ../vect/vect.cpp cloud.cpp main.cpp 
	$(CC) $(CFFLAGS) ../particule/particule.cpp ../vect/vect.cpp cloud.cpp main.cpp $(OPTION)
	mv a.out cloud.exe
	
run :
	cloud.exe
	rm -rf donnees.dat graphique.gnuplot

