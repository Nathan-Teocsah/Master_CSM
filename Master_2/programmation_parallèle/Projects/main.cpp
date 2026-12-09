#include <iostream>
#include "particule.h"
using namespace std;

//g++ *.cpp -I/usr/include/eigen3 -lOpen3D && a.out

void MinMax(cloud_particle& v, vector<vector<double>>& output){
    int n = v.size();
    for (int i=0;i<n;i++){
        if (i==0){
            output[0][0] = output[0][1] = v[0].x();
            output[1][0] = output[1][1] = v[0].y();
            output[2][0] = output[2][1] = v[0].z();
            continue;
        }
        if (v[i].x() < output[0][0])
            output[0][0] = v[i].x();
        if (v[i].y() < output[1][0])
            output[1][0] = v[i].y();
        if (v[i].z() < output[2][0])
            output[2][0] = v[i].z();

        if (v[i].x() > output[0][1])
            output[0][1] = v[i].x();
        if (v[i].y() > output[1][1])
            output[1][1] = v[i].y();
        if (v[i].z() > output[2][1])
            output[2][1] = v[i].z();
    }
};

void Diagnostic(cloud_particle& cloud){

    int N = cloud.size();

    double r_max = 0;
    double v_max = 0;

    int i_rmax = 0;
    int i_vmax = 0;

    for(int i=0; i<N; i++){

        double r = cloud[i].r().norm();
        double v = cloud[i].v().norm();

        if(r > r_max){
            r_max = r;
            i_rmax = i;
        }

        if(v > v_max){
            v_max = v;
            i_vmax = i;
        }
    }

    cout << "Particule la plus eloignee : " << i_rmax << endl;
    cout << "Position : " << cloud[i_rmax].r().norm() << endl;
    cout << "Vitesse : " << cloud[i_rmax].v().norm() << endl;

    cout << "Particule la plus rapide : " << i_vmax << endl;
    cout << "Position : " << cloud[i_vmax].r().norm() << endl;
    cout << "Vitesse : " << cloud[i_vmax].v().norm() << endl;
}

int main(){
    cloud_particle cloud(1000,1e-3);
    //cloud.affiche();
    for (int i=0;i<2000;i++){
        cloud.update();
        std::string title = "video/frame " + std::to_string(i) + ".png";
        if (i%50==0){
            cout << cloud.rayon_rms() <<endl;
            cloud.affiche(title);
        }
    }
    cout << cloud.rayon_rms() <<endl;
    
    vector<vector<double>> M(3,vector<double>(2,0.0));
    MinMax(cloud, M);
    cout << "time = " << cloud.t()<<endl;
    cout << "x_min = " << M[0][0] << " x_max = " << M[0][1] <<endl;
    cout << "y_min = " << M[1][0] << " y_max = " << M[1][1] <<endl;
    cout << "z_min = " << M[2][0] << " z_max = " << M[2][1] <<endl;
    cloud.afficher_graphique();
    //cloud.affiche();
    
}