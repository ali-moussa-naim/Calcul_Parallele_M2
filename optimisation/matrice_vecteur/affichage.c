#include "affichage.h"

/*
Fonction pour afficher le vecteur
vecteur : pointeur sur int64_t (tableau), représente le vecteur
*/
void display_vector(int64_t* vecteur)
{
    if(N <= 10)
    {
        for(int i = 0; i < N; i++)
        {
            printf("Valeur n%d: %" PRId64 " ", i, vecteur[i]);
            printf("\n");
        }
    }
}

/*
Fonction pour afficher une matrice de taille N * N
*/
void display_matrix(int64_t* matrice)
{
    if(N <= 10)
    {
        // Affichage des valeurs
        for(int i = 0; i < N; i++)
        {
            printf("Ligne %d:\n", i + 1);
            for(int j = 0; j < N; j++)
            {
                printf("%" PRId64 " ", matrice[i * N + j]);
            }

            printf("\n");
        }
    }
}


/*
Fonction pour afficher une matrice de taille N * N, tableau de tableau
*/
void display_matrix_2(int64_t** matrice)
{
    if(N <= 10)
    {
        // Affichage des valeurs
        for(int i = 0; i < N; i++)
        {
            printf("Ligne %d:\n", i + 1);
            for(int j = 0; j < N; j++)
            {
                printf("%" PRId64 " ", matrice[i][j]);
            }

            printf("\n");
        }
    }
}

/*
Fonction pour afficher un vecteur, tableau statique
*/
void display_vector_2(int64_t vecteur[N])
{
    if (N <= 10)
    {
        for (int i = 0; i < N; i++)
        {
            printf("Valeur n%d: %" PRId64 "\n", i, vecteur[i]);
        }
    }
}

/*
Fonction pour afficher une matrice, tableau statique 
*/
void display_matrix_3(int64_t matrice[N][N])
{
    if (N <= 10)
    {
        for (int i = 0; i < N; i++)
        {
            printf("Ligne %d:\n", i + 1);
            for (int j = 0; j < N; j++)
            {
                printf("%" PRId64 " ", matrice[i][j]);
            }
            printf("\n");
        }
    }
}