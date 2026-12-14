#ifndef CALCUL_AVX_H
#define CALCUL_AVX_H

#include "global.h"

static inline __m256i mul_epi64_avx(__m256i a, __m256i b);
void vec_mat_avx(const int64_t * restrict vec, const int64_t * restrict mat, int64_t * restrict res);
void mat_vec_avx(const int64_t * restrict mat, const int64_t * restrict vec, int64_t * restrict res); 
void mat_mat_avx(const int64_t * restrict mat1, const int64_t * restrict mat2, int64_t * restrict mat3);
static inline __m512i mul_epi64_avx512(__m512i a, __m512i b);
void vec_mat_avx512(const int64_t * restrict vec, const int64_t * restrict mat, int64_t * restrict res);
void mat_vec_avx512(const int64_t * restrict mat, const int64_t * restrict vec, int64_t * restrict res);
void mat_mat_avx512(const int64_t * restrict mat1, const int64_t * restrict mat2, int64_t * restrict mat3);

#endif