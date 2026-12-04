#include <iostream>
#include <vector>
#include "affiche.h"

using namespace std;

void affiche(const vector<double>& V, int n){
    cout << "[ ";
    n = (n<=V.size())? n:V.size();
    for (int i=0;i<n-1;i++)
        cout << V[i] << " ";
    if (n<V.size())
        cout << V[n-1]<<" ... ]"<<endl;
    else
        cout << V[n-1]<<" ]"<<endl;
}

/*
template <class T>
void affiche(const vector<T>& V){
    cout << "[ ";
    for (T v : V) 
        cout << v << " ";
    cout << "]"<< endl;
}
*/