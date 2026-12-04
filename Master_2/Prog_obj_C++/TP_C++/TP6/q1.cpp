#include <iostream>
#include <vector>
#include "affiche.h"
using namespace std;

int main(){
    vector<double> V(5,1.23);  
    affiche(V,3);
    affiche(V);
}