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
    double temps_moyen=0.0;
    for (int i=0;i<nb_pas_temps;i++){
        double start_time = MPI_Wtime();
        cloud.update();
        double end_time = MPI_Wtime(); // Fin de la mesure (tous les processus)
        double elapsed_time = end_time - start_time;
        temps_moyen += elapsed_time;
        if ((i%50==0)||(i==nb_pas_temps-1)){
            if (rank==0)
                cout << "\nRayon RMS : " << cloud.rayon_rms() 
                     << " --- temps : " << cloud.t() 
                     << " --- temps_calcul = " << elapsed_time*1000 << " ms."<<endl;
            cloud.affiche_terminal();
        }
    } 
    cloud.save();
    if (rank==0)
         cout << "\n---> Le temps moyen de calcul est : " << temps_moyen/nb_pas_temps*1000 << " ms."<<endl;
    MPI_Finalize();   
}