#include <iostream>
#include <chrono>
#include "cloud/cloud.h"
using namespace std;

//g++ *.cpp -I/usr/include/eigen3 -lOpen3D && a.out

int main(int argc, char **argv) {

    int nb_particule = 500;
    int nb_pas_temps = 1000;
    double dt = 0.0012;
    double epsilon = 0.05;

    if (argc > 1)
        nb_particule = stoi(argv[1]);
    if (argc > 2)
        nb_pas_temps = stoi(argv[2]);
    if (argc > 3)
        dt = stod(argv[3]);
    if (argc > 4)
        epsilon = stod(argv[4]);

    cloud_particle cloud(nb_particule,dt,epsilon);
    double temps_moyen=0.0;
    for (int i=0;i<nb_pas_temps;i++){
        auto debut = std::chrono::steady_clock::now();
        cloud.update();
        auto fin = std::chrono::steady_clock::now(); // Fin de la mesure (tous les processus)
        std::chrono::duration<double> elapsed_time = fin - debut;  // en secondes
        temps_moyen += elapsed_time.count();
        if ((i%50==0)||(i==nb_pas_temps-1)){
            cout << "\nRayon RMS : " << cloud.rayon_rms() 
                    << " --- temps : " << cloud.t() 
                    << " --- temps_calcul = " << elapsed_time.count()*1000 << " ms."<<endl;
            cloud.affiche_terminal();
        }
    } 
    cloud.save();
    cout << "\n---> Le temps moyen de calcul est : " << temps_moyen/nb_pas_temps*1000 << " ms."<<endl;
    
}