#include "calcul.h"

/*
Fonction pour calculer vecteur * Matrice
*/
int64_t* comp_vec_mat(int64_t* vecteur, int64_t* matrice)
{
    // Déclaration de la variable finale (vecteur)
    int64_t* res = (int64_t*)malloc(sizeof(int64_t) * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit vecteur * matrice
    for(int i = 0; i < N; i++)
    {
        res[i] = 0.0f;
        for(int j = 0; j < N; j++)
        {
           res[i] +=  matrice[j * N + i] * vecteur[j];
        }
    }

    return res;
}

/*
Fonction pour calculer vecteur * Matrice, avec une matrice tableau tableau
*/
int64_t* comp_vec_mat_2(int64_t* vecteur, int64_t** matrice)
{
    // Déclaration de la variable final, un vecteur
    int64_t* res = (int64_t*)malloc(sizeof(int64_t) * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit vecteur * Matrice
    for(int i = 0; i < N; i++)
    {
        res[i] = 0.0f;
        for(int j = 0; j < N; j++)
        {
            res[i] += matrice[j][i] * vecteur[j];
        }
    }

    return res;
}

/*
Fonction pour calculer Vecteur * Matrice, avec des tableaux statiques
*/
void comp_vec_mat_3(int64_t vecteur[N], int64_t matrice[N][N], int64_t res[N])
{
    for (int i = 0; i < N; i++)
    {
        int64_t somme = 0;
        for (int j = 0; j < N; j++)
        {
            somme += matrice[j][i] * vecteur[j];
        }
        res[i] = somme;
    }
}

/*
Fonction pour calculer Matrice * Vecteur
*/
int64_t* comp_mat_vec(int64_t* matrice, int64_t* vecteur)
{
    // Dclaration de la variable finale(vecteur)
    int64_t* res = (int64_t*)malloc(sizeof(int64_t) * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit matrice * vecteur
    for(int i = 0; i < N; i++)
    {
        res[i] = 0.0f;
        for(int j = 0; j < N; j++)
        {
            res[i] += matrice[i * N + j] * vecteur[j];
        }
    }

    return res;
}

/*
Fonction pour calculer Matrice * Vecteur, avec matrice tableau * tableau
*/
int64_t* comp_mat_vec_2(int64_t** matrice, int64_t* vecteur)
{
    // Dclaration de la variable finale(vecteur)
    int64_t* res = (int64_t*)malloc(sizeof(int64_t) * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit matrice * vecteur
    for(int i = 0; i < N; i++)
    {
        res[i] = 0.0f;
        for(int j = 0; j < N; j++)
        {
            res[i] += matrice[i][j] * vecteur[j];
        }
    }

    return res;
}

/*
Fonction pour calculer Matrice * Vecteur, avec tableaux statiques
*/
void comp_mat_vec_3(int64_t vecteur[N], int64_t matrice[N][N], int64_t res[N])
{
    for (int i = 0; i < N; i++)
    {
        int64_t somme = 0;
        for (int j = 0; j < N; j++)
        {
            somme += matrice[i][j] * vecteur[j];
        }
        res[i] = somme;
    }
}

/*
Fonction pour calculer Matrice * Matrice
*/
int64_t* comp_mat_mat(int64_t* mat1, int64_t* mat2)
{
    // Déclaration de la variable finale(matrice)
    int64_t* res = (int64_t*)malloc(sizeof(int64_t) * N * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit matrice * matrice
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            res[i * N + j] = 0UL;
            for(int k = 0; k < N; k++)
            {
                res[i * N + j] += mat1[i * N + k] * mat2[k * N + j];
            }
        }
    }

    return res;
}

/*
Fonction pour calculer Matrice * Matrice, matrice tableau * tableau
*/
int64_t** comp_mat_mat_2(int64_t** mat1, int64_t** mat2)
{
    // Déclaration de la variable finale(matrice)
    int64_t** res = (int64_t**)malloc(sizeof(int64_t*) * N);

    // Vérification de la variable res
    if(res == NULL)
        return NULL;

    // Calcul du produit matrice * matrice
    for(int i = 0; i < N; i++)
    {
        res[i] = (int64_t*)malloc(sizeof(int64_t) * N);
        for(int j = 0; j < N; j++)
        {
            res[i][j] = 0UL;
            for(int k = 0; k < N; k++)
            {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }

    return res;
}

/*
Fonction pour calculer Matrice * Matrice, avec tableaux statiques
*/
void comp_mat_mat_3(int64_t mat1[N][N], int64_t mat2[N][N], int64_t res[N][N])
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            int64_t somme = 0;
            for (int k = 0; k < N; k++)
            {
                somme += mat1[i][k] * mat2[k][j];
            }
            res[i][j] = somme;
        }
    }
}

/*
Fonction pour comparer les résultats
*/
int verifier(const int64_t* seq, const int64_t* avx, const char* nom) 
{
    for(int i = 0; i < N; i++) 
    {
        if(seq[i] != avx[i]) 
        {
            fprintf(stderr, "[ERREUR] %s differe a l'indice %d : seq=%ld vs avx2=%ld\n",
                    nom, i, seq[i], avx[i]);
            return 0;
        }
    }
    return 1;
}

int verifier_2(const int64_t* seq, const int64_t* avx, const char* nom) 
{
    for(int i = 0; i < N * N; i++) 
    {
        if(seq[i] != avx[i]) 
        {
            fprintf(stderr, "[ERREUR] %s differe a l'indice %d : seq=%ld vs avx2=%ld\n",
                    nom, i, seq[i], avx[i]);
            return 0;
        }
    }
    return 1;
}