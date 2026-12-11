#ifndef H_AFFICHE
#define H_AFFICHE
#include <vector>


template <class T>
void affiche(const std::vector<T>& V, int n){
    std::cout << "[ ";
    n = (n<=V.size())? n:V.size();
    for (int i=0;i<n-1;i++)
        std::cout << V[i] << " ";
    if (n<V.size())
        std::cout << V[n-1]<<" ... ]"<<std::endl;
    else
        std::cout << V[n-1]<<" ]"<<std::endl;
}

template <class T>
void affiche(const std::vector<T>& V){
    std::cout << "[ ";
    for (T v : V) 
        std::cout << v << " ";
    std::cout << "]"<< std::endl;
}

#endif