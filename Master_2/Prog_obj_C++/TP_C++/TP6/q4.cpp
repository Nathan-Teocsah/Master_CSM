#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n = 2;
    int m = 3;
    vector<vector<double>> M(n,vector<double>(m,7));
    vector<vector<double>>::iterator it_ligne;
    vector<double>::iterator it_col;
    for (it_ligne = M.begin(); it_ligne != M.end(); ++it_ligne){
        cout << "| ";
        for (it_col = it_ligne->begin(); it_col != it_ligne->end(); it_col++)
            cout << *it_col << " ";
        cout << "|" << endl;
    }
}