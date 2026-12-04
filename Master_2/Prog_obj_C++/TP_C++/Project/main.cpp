#include <iostream>
#include <cmath>
#include "TFourier.h"
using namespace std;

Complexe f(double x){
    return sin(2*M_PI*x);
};

int main(){
    FTVector V(f,64);
    FTVector V1 = V;
    V.Fourier();
    V.FourierInverse();
    V.save("trans");
    //V1.Fourier(16);
}