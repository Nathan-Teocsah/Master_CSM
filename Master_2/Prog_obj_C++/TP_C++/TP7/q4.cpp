#include "Vec.h"
#include <iostream>
using namespace std;

template <class T>
void testerVec(const T& valeur1,const T& valeur2,const T& valeur3)
{
    Vec<T> V(5,valeur1);
    Vec<T> W(6,valeur2);
    V.affiche();
    V.init(valeur3);
    V.affiche();
    (V+W).affiche();

}

int main()
{
    cout << "Test double : ";
    testerVec<double>(2.5,3,7.7);

    cout << "Test int : ";
    testerVec<int>(7,81,1);

    cout << "Test string : ";
    testerVec<string>("Bonjour"," toi","Re-bonjour");

    return 0;
}