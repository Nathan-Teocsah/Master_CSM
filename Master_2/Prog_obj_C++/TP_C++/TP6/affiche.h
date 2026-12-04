#ifndef H_AFFICHE
#define H_AFFICHE
#include <vector>


void affiche(std::vector<double>&, int);

template <class T>
void affiche(const std::vector<T>& V){
    std::cout << "[ ";
    for (T v : V) 
        std::cout << v << " ";
    std::cout << "]"<< std::endl;
}

#endif