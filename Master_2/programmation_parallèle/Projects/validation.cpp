#include <iostream>
#include "parrallel_cloud/parallel_cloud.h"
#include "mpi.h"
using namespace std;

int main(int argc, char **argv) {

    int nb_particule = 1000;
    int nb_pas_temps = 1000;
    double dt = 1e-3;
    double epsilon = 0.02;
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
    
    int P;
    MPI_Comm_size(MPI_COMM_WORLD, &P);
    cloud_particle cloud(nb_particule,dt,epsilon,P-1);
    cloud.send_cloud();
    cloud.recv_cloud();
    cloud.send_r();
    cloud.recv_r();
    for (int i=0;i<nb_pas_temps;i++){
        cloud.update();
        cloud.send_r();
        cloud.recv_r();
        if (rank==P-1)
            cout << " progress = " << 100.0*i/(nb_pas_temps-1)<<endl;
    } 
    cloud.save("erreur position");
    MPI_Finalize();   
}