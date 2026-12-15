#include <iostream>
#include <set>
using namespace std;

int main(){
    multiset<int> M = {5, 2, 8, 1, 4, 2};
    M.insert(3);

    for (int x : M)
        cout << x << " ";
    cout << endl;
}