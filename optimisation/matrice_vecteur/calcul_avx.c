#include "calcul_avx.h"

// Multiplication vectorielle de 4 entiers int64_t en AVX2
static inline __m256i mul_epi64_avx(__m256i a, __m256i b) 
{
    __m256i a_hi = _mm256_srli_epi64(a, 32);
    __m256i b_hi = _mm256_srli_epi64(b, 32);

    __m256i lo_lo = _mm256_mul_epu32(a, b);
    __m256i hi_lo = _mm256_mul_epu32(a_hi, b);
    __m256i lo_hi = _mm256_mul_epu32(a, b_hi);

    __m256i cross = _mm256_slli_epi64(_mm256_add_epi64(hi_lo, lo_hi), 32);
    return _mm256_add_epi64(lo_lo, cross);
}

/*
Fonction qui fait le calcul Vecteur * Matrice
*/
void vec_mat_avx(const int64_t * restrict vec, const int64_t * restrict mat, int64_t * restrict res)
{
    for(int j = 0; j < N; j++) 
    {
        res[j] = 0;
    }

    for(int i = 0; i < N; i++) 
    {
        __m256i vvec = _mm256_set1_epi64x(vec[i]);
        int j = 0;

        // On fait les opérations par paquet de 4 
        for (; j + 4 <= N; j += 4) 
        {
            __m256i vmat = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vres = _mm256_loadu_si256((const __m256i *)&res[j]);
            __m256i vprod = mul_epi64_avx(vvec, vmat);
            vres = _mm256_add_epi64(vres, vprod);
            _mm256_storeu_si256((__m256i *)&res[j], vres);
        }

        // On calcule le reste
        for(; j < N; j++) 
        {
            res[j] += vec[i] * mat[i * N + j];
        }
    }
}

/*
Fonction qui fait le calcul Matrice * Vecteur
*/
void mat_vec_avx(const int64_t * restrict mat, const int64_t * restrict vec, int64_t * restrict res) 
{
    for(int i = 0; i < N; i++) {
        __m256i vsum = _mm256_setzero_si256();
        int j = 0;

        // On fait les opérations par paquet de 4 
        for(; j + 4 <= N; j += 4) 
        {
            __m256i vmat = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vvec = _mm256_loadu_si256((const __m256i *)&vec[j]);
            __m256i vprod = mul_epi64_avx(vmat, vvec);
            vsum = _mm256_add_epi64(vsum, vprod);
        }

        // Réduction horizontale des 4 voies de vsum
        __m128i low  = _mm256_castsi256_si128(vsum);
        __m128i high = _mm256_extracti128_si256(vsum, 1);
        __m128i sum128 = _mm_add_epi64(low, high);
        int64_t sum = _mm_extract_epi64(sum128, 0) + _mm_extract_epi64(sum128, 1);

        // On calcule le reste
        for(; j < N; j++) 
        {
            sum += mat[i * N + j] * vec[j];
        }
        res[i] = sum;
    }
}

/*
Fonction qui calcule Matrice * Matrice en AVX2 
*/
void mat_mat_avx(const int64_t * restrict mat1, const int64_t * restrict mat2, int64_t * restrict mat3) 
{
    for(int i = 0; i < N; i++) 
    {
        for(int j = 0; j < N; j++) 
        {
            __m256i vsum = _mm256_setzero_si256();
            int k = 0;

            // Parcours de k par paquets de 4
            for(; k + 4 <= N; k += 4) 
            {
                // 4 éléments contigus de la ligne i de mat1
                __m256i vmat1 = _mm256_loadu_si256((const __m256i *)&mat1[i * N + k]);

                // 4 éléments de la colonne j de mat2
                __m256i vmat2 = _mm256_setr_epi64x(
                    mat2[k * N + j],
                    mat2[(k + 1) * N + j],
                    mat2[(k + 2) * N + j],
                    mat2[(k + 3) * N + j]
                );

                __m256i vprod = mul_epi64_avx(vmat1, vmat2);
                vsum = _mm256_add_epi64(vsum, vprod);
            }

            __m128i low    = _mm256_castsi256_si128(vsum);
            __m128i high   = _mm256_extracti128_si256(vsum, 1);
            __m128i sum128 = _mm_add_epi64(low, high);
            int64_t sum    = _mm_extract_epi64(sum128, 0) + _mm_extract_epi64(sum128, 1);

            // Calcul du reste
            for(; k < N; k++) 
            {
                sum += mat1[i * N + k] * mat2[k * N + j];
            }

            mat3[i * N + j] = sum;
        }
    }
}