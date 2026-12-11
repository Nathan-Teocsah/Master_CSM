#include <iostream>
#include <vector>
#include <cassert>
#include "affiche.h"
using namespace std;

template <class T1, class T2, class T3>
void Somme(vector<T1>& A, vector<T2>& B, vector<T3>& C){
    assert(A.size()==B.size());
    int n = A.size();
    C = vector<T3>(n);
    for (int i=0;i<n;i++){
        C[i] = A[i] + B[i];
    }
}

int main(){
    vector<double> A(2,2.3);
    vector<double> B(2,1.3);
    vector<double> C(3,7);
    Somme(A,B,C);
    affiche(C);

    vector<double> a(2,2.3);
    vector<int> b(2,1.3);
    vector<double> c(3,7);
    Somme(a,b,c);
    affiche(c);
}