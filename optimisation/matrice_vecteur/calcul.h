#ifndef CALCUL_H
#define CALCUL_H

#include "global.h"

int64_t* comp_vec_mat(int64_t* vecteur, int64_t* matrice);
int64_t* comp_vec_mat_2(int64_t* vecteur, int64_t** matrice);
void comp_vec_mat_3(int64_t vecteur[N], int64_t matrice[N][N], int64_t res[N]);
int64_t* comp_mat_vec(int64_t* matrice, int64_t* vecteur);
int64_t* comp_mat_vec_2(int64_t** matrice, int64_t* vecteur);
void comp_mat_vec_3(int64_t vecteur[N], int64_t matrice[N][N], int64_t res[N]);
int64_t* comp_mat_mat(int64_t* mat1, int64_t* mat2);
int64_t** comp_mat_mat_2(int64_t** mat1, int64_t** mat2);
void comp_mat_mat_3(int64_t mat1[N][N], int64_t mat2[N][N], int64_t res[N][N]);
int verifier(const int64_t* seq, const int64_t* avx, const char* nom);
int verifier_2(const int64_t* seq, const int64_t* avx, const char* nom);


#endif 