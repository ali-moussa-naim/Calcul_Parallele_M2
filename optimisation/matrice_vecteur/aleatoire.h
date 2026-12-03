#ifndef ALEATOIRE_H
#define ALEATOIRE_H

#include "global.h"

int64_t random_int64_posix(void);
int64_t* gen_vector_rand();
int64_t* gen_matrix_rand();
int64_t** gen_matrix_rand_2();
void gen_vector_rand_2(int64_t vecteur[N]);
void gen_matrix_rand_3(int64_t matrice[N][N]);

#endif 