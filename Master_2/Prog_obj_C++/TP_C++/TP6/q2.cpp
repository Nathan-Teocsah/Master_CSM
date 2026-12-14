#include <iostream>
#include <vector>
#include <iterator>
#include "affiche.h"
using namespace std;

int main(){
    vector<double> A(1);
    A.clear();
    istream_iterator<double> iss(cin);
    istream_iterator<double> eos;
    cout << *eos;
    while (iss != eos){
        A.push_back(*iss);
        iss++;
    }
    cout << endl;
    affiche(A);
}