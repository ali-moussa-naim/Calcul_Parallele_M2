#ifndef MESURE_AVX_H
#define MESURE_AVX_H

#include "global.h"
#include "calcul_avx.h"
#include "ccount.h"

double mesure_vec_mat_avx(int64_t* vecteur, int64_t* matrice);
double mesure_mat_vec_avx(int64_t* matrice, int64_t* vecteur);
double mesure_mat_mat_avx(int64_t* matrice1, int64_t* matrice2);
double mesure_vec_mat_avx512(int64_t* vecteur, int64_t* matrice);
double mesure_mat_vec_avx512(int64_t* matrice, int64_t* vecteur);
double mesure_mat_mat_avx512(int64_t* matrice1, int64_t* matrice2);


#endif 