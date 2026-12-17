#include <iostream>
#include "parrallel_cloud/parallel_cloud.h"
#include "mpi.h"
using namespace std;

int main(int argc, char **argv) {

    int nb_particule = 500;
    int nb_pas_temps = 1000;
    double dt = 0.0012;
    double epsilon = 0.05;
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  

    if (argc > 1)
        nb_particule = stoi(argv[1]);
    if (argc > 2)
        nb_pas_temps = stoi(argv[2]);
    if (argc > 3)
        dt = stod(argv[3]);
    if (argc > 4)
        epsilon = stod(argv[4]);

    cloud_particle cloud(nb_particule,dt,epsilon);
    for (int i=0;i<nb_pas_temps;i++){
        cloud.update();
        
        if ((i%50==0)||(i==nb_pas_temps-1)){
            if (rank==0)
                cout << "\nRayon RMS : " << cloud.rayon_rms() << " --- temps : " << cloud.t() <<endl;
            cloud.affiche_terminal();
        }
    } 
    cloud.save();
    MPI_Finalize();   
}