#include <iostream>
#include <vector>
#include <array>
using namespace std;

int main(){
    double step =0.05;
    double xmin = -1;
    double xmax = 1;
    double ymin = -1;
    double ymax = 1;
    int nx = (xmax-xmin)/step;
    int ny = (ymax-ymin)/step;
    vector<vector<bool>> graph(nx,vector<bool>(ny,false));
    vector<array<double,2>> vec(2);
    vec[0] = array<double,2>{0,0};
    vec[1] = array<double,2>{0.5,0.5};

    int n = vec.size();
    for (int i=0;i<n;i++){
        if (vec[i][0] >= xmin && vec[i][0] <= xmax && vec[i][1] >= ymin && vec[i][1] <= ymax){
            int I = (vec[i][0]-xmin)/step;
            int J = (vec[i][1]-ymin)/step;
            graph[I][J] = true;
        }
    }
    for (int i=0; i<nx+1;i++)
        cout << "--";
    cout << endl;
    for (int i=0; i<nx;i++){
        cout << "|";
        for (int j=0; j<ny;j++){
            if (graph[i][j])
                cout << "-X" ;
            else
                cout << "  ";
        }
        cout << "|" << endl;
    }
    for (int i=0; i<nx+1;i++)
        cout << "--";
    cout<<endl;

}
