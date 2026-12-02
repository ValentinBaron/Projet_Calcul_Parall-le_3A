#include <mpi.h>
#include <iostream>
#include <filesystem>
#include "parametres.h"
#include "fonctions.h"
#include "bicgstab.h"
#include "prod_matvec.h"
#include "charge.h"

using namespace std;

// Sauvegarde la solution dans solution/solution.<iter>.dat
// Le dossier solution/ est créé s'il n'existe pas
// Colonnes : t x y u (une ligne par point intérieur)
void save_solution(double *U, double t, int iter, parametres Param)
{
    int Nx = Param.Nx;
    int Ny = Param.Ny;
    double dx = Param.Lx / (Nx+1);
    double dy = Param.Ly / (Ny+1);

    // Création du dossier (ne fait rien s'il existe déjà)
    std::filesystem::create_directory("solution");

    char filename[100];
    sprintf(filename, "solution/solution.%03d.dat", iter);

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier %s\n", filename);
        return;
    }

    for (int k = 0; k < Nx * Ny; k++) {
        int j = k / Nx;
        int i = k % Nx;
        double x = (i+1) * dx;
        double y = (j+1) * dy;

        fprintf(f, "%f %f %f %f\n", t, x, y, U[k]);
    }

    fclose(f);
}

int main(int argc, char *argv[]){

    int rank, nproc, iBeg, iEnd;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Récupération des paramètres

    if (rank == -1){
    cout << " -- Début du programme -- " << endl;
    cout << "--------------------------" << endl;
    }

    parametres Param;
    lireParametres(Param);

    int Nx = Param.Nx;
    int Ny = Param.Ny;
    int nb_iter = Param.Tf / Param.dt;
    int cas = Param.cas;
    double D = Param.D;
    double dt = Param.dt;
    double Lx = Param.Lx;
    double Ly = Param.Ly;
    double dx = Lx / Nx;
    double dy = Ly / Ny;

    if (rank == -1){
    if ((Lx == 0.0) or (Ly == 0.0)){
        cout << "| - Erreur de lecture du domaine !" << endl;
        return 1;
    }

    if (cas == 0){
        cout << "| - Erreur : aucun cas lu !" << endl;
        return 1;
    }

    cout << "| - Choix des paramètres : " << endl;
    cout << "| Lx = " << Lx << " ; Ly = " << Ly << endl;
    cout << "| D = " << D << endl;
    cout << "| Nx = " << Nx << " ; Ny = " << Ny << endl;
    cout << "| Pas de temps dt = " << dt << " ; Temps final Tf = " << Param.Tf << endl;

    if (cas == 1){
        cout << "| - Solution choisie : solution stationnaire avec g et h nulle" << endl;
        cout << "| - Cas stationnaire : comparaison avec une solution analytique " << endl;
    }
    if (cas == 2){
        cout << "| - Solution choisie : solution stationnaire avec g = h = sin(x)+cos(y)" << endl;
        cout << "| - Cas stationnaire : comparaison avec une solution analytique " << endl;
    }
    if (cas == 3){
        cout << "| - Solution choisie : solution instationnaire périodique" << endl;
    }
    }

    // Distribution des cellules
    charge_c(rank, Ny, nproc, &iBeg, &iEnd);
    int N_loc = iEnd - iBeg + 1;
    printf("Rank %d : iBeg=%d, iEnd=%d, N_loc=%d\n", rank, iBeg, iEnd, N_loc);

    // -------- Début de la résolution numérique ---------

    double *U = (double*)malloc(Nx * Ny * sizeof(double));
    double *U0 = (double*)malloc(Nx * Ny * sizeof(double));
    double *B = (double*)malloc(Nx * Ny * sizeof(double));

    // Initialisation à t = 0
    double t = 0.0;
    for (int k = 0; k < Nx * Ny; k++) {
        U0[k] = 0.0;
        U[k] = U0[k];
        B[k] = 0.0;
    }

    // cout << "| - Initialisation des variables réussies " << endl;
    // cout << "| - Début de la boucle en temps " << endl;

    // Boucle en temps
    for (int iter = 1; iter <= nb_iter; iter++) {
        
        t += dt;
        int kmax = 1000;
        double eps = 1e-6;
        
        // Initialisation de la solution
        for (int k = 0; k < Nx * Ny; k++) U[k] = U0[k];
        
        // Mise à jour du second membre
        second_membre(B, U0, t, Param);
        
        // Résolution par BiCGStab
        bicgstab(Nx*Ny, B, U, kmax, eps, Param);

        // Échange des pointeurs
        double *temp = U0;
        U0 = U;
        U = temp;
        
        // Écriture tous les 10 pas de temps : colonnes t x y u
        if (iter % 10 == 0)
            save_solution(U0, t, iter, Param);

        // Calcul de l'erreur dans le cas stationnaire et pour D = 1
        if (((cas == 1) or (cas == 2)) and (abs(D-1.0) < 1e-04)){
            
            double error = 0.0;

            for (int k = 0; k < Nx*Ny; k++) {
                int j = k / Nx;
                int i = k % Nx;
                double x = (i+1) * dx;
                double y = (j+1) * dy;

                double err = abs(U0[k] - sol_u(x, y, Param));
                if (err >= error){error = err;}
            }

            cout << "| - Erreur au temps " << t << " : " << error << endl;
        }
    }

    //cout << "| - Fin de la boucle en temps " << endl;

    free(U0);
    free(U);
    free(B);

    cout << "| - Fin du programme " << endl;
    MPI_Finalize();
    
    return 0;
}