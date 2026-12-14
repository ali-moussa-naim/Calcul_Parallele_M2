#include "calcul_avx.h"


/*
AVX2 n'a pas de multiplication 64 bits native : on l'émule avec
_mm256_mul_epu32 (32 bits bas x 32 bits bas -> 64 bits).

Version générale : 2 décalages + 3 multiplications + 1 décalage + 2 additions.
*/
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
Version où a est constant dans la boucle (valeur diffusée) : on calcule
a_hi une seule fois en dehors de la boucle, ce qui économise 1 décalage
par produit.
*/
static inline __m256i mul_epi64_avx_pre(__m256i a, __m256i a_hi, __m256i b)
{
    __m256i b_hi = _mm256_srli_epi64(b, 32);

    __m256i lo_lo = _mm256_mul_epu32(a, b);
    __m256i hi_lo = _mm256_mul_epu32(a_hi, b);
    __m256i lo_hi = _mm256_mul_epu32(a, b_hi);

    __m256i cross = _mm256_slli_epi64(_mm256_add_epi64(hi_lo, lo_hi), 32);
    return _mm256_add_epi64(lo_lo, cross);
}

/*
Fonction qui fait le calcul Vecteur * Matrice AVX2
*/
void vec_mat_avx(const int64_t * restrict vec, const int64_t * restrict mat, int64_t * restrict res)
{
    for (int j = 0; j < N; j++)
    {
        res[j] = 0;
    }

    for (int i = 0; i < N; i++)
    {
        __m256i vvec    = _mm256_set1_epi64x(vec[i]);
        __m256i vvec_hi = _mm256_srli_epi64(vvec, 32);   /* calculé 1 fois par i */
        int j = 0;

        // Déroulement par paquets de 8 (2 registres YMM)
        for (; j + 8 <= N; j += 8)
        {
            __m256i vmat0 = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vmat1 = _mm256_loadu_si256((const __m256i *)&mat[i * N + j + 4]);

            __m256i vres0 = _mm256_loadu_si256((const __m256i *)&res[j]);
            __m256i vres1 = _mm256_loadu_si256((const __m256i *)&res[j + 4]);

            vres0 = _mm256_add_epi64(vres0, mul_epi64_avx_pre(vvec, vvec_hi, vmat0));
            vres1 = _mm256_add_epi64(vres1, mul_epi64_avx_pre(vvec, vvec_hi, vmat1));

            _mm256_storeu_si256((__m256i *)&res[j], vres0);
            _mm256_storeu_si256((__m256i *)&res[j + 4], vres1);
        }

        // Paquet simple de 4
        for (; j + 4 <= N; j += 4)
        {
            __m256i vmat = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vres = _mm256_loadu_si256((const __m256i *)&res[j]);
            vres = _mm256_add_epi64(vres, mul_epi64_avx_pre(vvec, vvec_hi, vmat));
            _mm256_storeu_si256((__m256i *)&res[j], vres);
        }

        // Reliquat scalaire (en unsigned : pas de débordement signé indéfini)
        for (; j < N; j++)
        {
            res[j] = (int64_t)((uint64_t)res[j] + (uint64_t)vec[i] * (uint64_t)mat[i * N + j]);
        }
    }
}

/*
Fonction qui fait le calcul Matrice * Vecteur AVX2
*/
void mat_vec_avx(const int64_t * restrict mat, const int64_t * restrict vec, int64_t * restrict res)
{
    for (int i = 0; i < N; i++)
    {
        __m256i vsum0 = _mm256_setzero_si256();
        __m256i vsum1 = _mm256_setzero_si256();
        int j = 0;

        // Déroulement par paquets de 8 (2 accumulateurs indépendants)
        for (; j + 8 <= N; j += 8)
        {
            __m256i vmat0 = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vvec0 = _mm256_loadu_si256((const __m256i *)&vec[j]);

            __m256i vmat1 = _mm256_loadu_si256((const __m256i *)&mat[i * N + j + 4]);
            __m256i vvec1 = _mm256_loadu_si256((const __m256i *)&vec[j + 4]);

            vsum0 = _mm256_add_epi64(vsum0, mul_epi64_avx(vmat0, vvec0));
            vsum1 = _mm256_add_epi64(vsum1, mul_epi64_avx(vmat1, vvec1));
        }

        __m256i vsum = _mm256_add_epi64(vsum0, vsum1);

        // Paquet simple de 4
        for (; j + 4 <= N; j += 4)
        {
            __m256i vmat = _mm256_loadu_si256((const __m256i *)&mat[i * N + j]);
            __m256i vvec = _mm256_loadu_si256((const __m256i *)&vec[j]);
            vsum = _mm256_add_epi64(vsum, mul_epi64_avx(vmat, vvec));
        }

        // Réduction horizontale
        __m128i low    = _mm256_castsi256_si128(vsum);
        __m128i high   = _mm256_extracti128_si256(vsum, 1);
        __m128i sum128 = _mm_add_epi64(low, high);
        uint64_t sum   = (uint64_t)_mm_extract_epi64(sum128, 0)
                       + (uint64_t)_mm_extract_epi64(sum128, 1);

        // Reliquat scalaire
        for (; j < N; j++)
        {
            sum += (uint64_t)mat[i * N + j] * (uint64_t)vec[j];
        }
        res[i] = (int64_t)sum;
    }
}

/*
Fonction qui calcule Matrice * Matrice en AVX2 (ordre i - k - j)
*/
void mat_mat_avx(const int64_t * restrict mat1, const int64_t * restrict mat2, int64_t * restrict mat3)
{
    for (int i = 0; i < N * N; i++)
    {
        mat3[i] = 0;
    }

    for (int i = 0; i < N; i++)
    {
        for (int k = 0; k < N; k++)
        {
            __m256i vmat1    = _mm256_set1_epi64x(mat1[i * N + k]);
            __m256i vmat1_hi = _mm256_srli_epi64(vmat1, 32);   /* calculé 1 fois par (i,k) */
            int j = 0;

            // Parcours contigu de la ligne k de mat2 et de la ligne i de mat3 par paquets de 4
            for (; j + 4 <= N; j += 4)
            {
                __m256i vmat2 = _mm256_loadu_si256((const __m256i *)&mat2[k * N + j]);
                __m256i vmat3 = _mm256_loadu_si256((const __m256i *)&mat3[i * N + j]);

                __m256i vprod = mul_epi64_avx_pre(vmat1, vmat1_hi, vmat2);
                vmat3 = _mm256_add_epi64(vmat3, vprod);

                _mm256_storeu_si256((__m256i *)&mat3[i * N + j], vmat3);
            }

            // Reliquat scalaire si N n'est pas multiple de 4
            for (; j < N; j++)
            {
                mat3[i * N + j] = (int64_t)((uint64_t)mat3[i * N + j]
                                + (uint64_t)mat1[i * N + k] * (uint64_t)mat2[k * N + j]);
            }
        }
    }
}


/*
Avec AVX-512DQ (-mavx512dq ou -march=native sur un CPU compatible),
la multiplication 64 bits existe en une seule instruction : vpmullq.
Sinon, on retombe sur l'émulation à base de _mm512_mul_epu32.
*/
#ifdef __AVX512DQ__

static inline __m512i mul_epi64_avx512(__m512i a, __m512i b)
{
    return _mm512_mullo_epi64(a, b);
}

#else

static inline __m512i mul_epi64_avx512(__m512i a, __m512i b)
{
    __m512i a_hi = _mm512_srli_epi64(a, 32);
    __m512i b_hi = _mm512_srli_epi64(b, 32);

    __m512i lo_lo = _mm512_mul_epu32(a, b);
    __m512i hi_lo = _mm512_mul_epu32(a_hi, b);
    __m512i lo_hi = _mm512_mul_epu32(a, b_hi);

    __m512i cross = _mm512_slli_epi64(_mm512_add_epi64(hi_lo, lo_hi), 32);
    return _mm512_add_epi64(lo_lo, cross);
}

#endif

/*
Fonction qui fait le calcul Vecteur * Matrice en AVX512
*/
void vec_mat_avx512(const int64_t * restrict vec, const int64_t * restrict mat, int64_t * restrict res)
{
    for (int j = 0; j < N; j++)
    {
        res[j] = 0;
    }

    for (int i = 0; i < N; i++)
    {
        __m512i vvec = _mm512_set1_epi64(vec[i]);
        int j = 0;

        // Déroulement par paquets de 16 (2 registres ZMM)
        for (; j + 16 <= N; j += 16)
        {
            __m512i vmat0 = _mm512_loadu_si512((const void *)&mat[i * N + j]);
            __m512i vmat1 = _mm512_loadu_si512((const void *)&mat[i * N + j + 8]);

            __m512i vres0 = _mm512_loadu_si512((const void *)&res[j]);
            __m512i vres1 = _mm512_loadu_si512((const void *)&res[j + 8]);

            vres0 = _mm512_add_epi64(vres0, mul_epi64_avx512(vvec, vmat0));
            vres1 = _mm512_add_epi64(vres1, mul_epi64_avx512(vvec, vmat1));

            _mm512_storeu_si512((void *)&res[j], vres0);
            _mm512_storeu_si512((void *)&res[j + 8], vres1);
        }

        // Paquet simple de 8
        for (; j + 8 <= N; j += 8)
        {
            __m512i vmat = _mm512_loadu_si512((const void *)&mat[i * N + j]);
            __m512i vres = _mm512_loadu_si512((const void *)&res[j]);
            vres = _mm512_add_epi64(vres, mul_epi64_avx512(vvec, vmat));
            _mm512_storeu_si512((void *)&res[j], vres);
        }

        // Reliquat scalaire
        for (; j < N; j++)
        {
            res[j] = (int64_t)((uint64_t)res[j] + (uint64_t)vec[i] * (uint64_t)mat[i * N + j]);
        }
    }
}

/*
Fonction qui fait le calcul Matrice * Vecteur en AVX512
*/
void mat_vec_avx512(const int64_t * restrict mat, const int64_t * restrict vec, int64_t * restrict res)
{
    for (int i = 0; i < N; i++)
    {
        __m512i vsum0 = _mm512_setzero_si512();
        __m512i vsum1 = _mm512_setzero_si512();
        int j = 0;

        // Déroulement par paquets de 16 (2 accumulateurs indépendants)
        for (; j + 16 <= N; j += 16)
        {
            __m512i vmat0 = _mm512_loadu_si512((const void *)&mat[i * N + j]);
            __m512i vvec0 = _mm512_loadu_si512((const void *)&vec[j]);

            __m512i vmat1 = _mm512_loadu_si512((const void *)&mat[i * N + j + 8]);
            __m512i vvec1 = _mm512_loadu_si512((const void *)&vec[j + 8]);

            vsum0 = _mm512_add_epi64(vsum0, mul_epi64_avx512(vmat0, vvec0));
            vsum1 = _mm512_add_epi64(vsum1, mul_epi64_avx512(vmat1, vvec1));
        }

        __m512i vsum = _mm512_add_epi64(vsum0, vsum1);

        // Paquet simple de 8
        for (; j + 8 <= N; j += 8)
        {
            __m512i vmat = _mm512_loadu_si512((const void *)&mat[i * N + j]);
            __m512i vvec = _mm512_loadu_si512((const void *)&vec[j]);
            vsum = _mm512_add_epi64(vsum, mul_epi64_avx512(vmat, vvec));
        }

        uint64_t sum = (uint64_t)_mm512_reduce_add_epi64(vsum);

        // Reliquat scalaire
        for (; j < N; j++)
        {
            sum += (uint64_t)mat[i * N + j] * (uint64_t)vec[j];
        }
        res[i] = (int64_t)sum;
    }
}

/*
Fonction qui calcule Matrice * Matrice en AVX512 (ordre i - k - j)
*/
void mat_mat_avx512(const int64_t * restrict mat1, const int64_t * restrict mat2, int64_t * restrict mat3)
{
    for (int i = 0; i < N * N; i++)
    {
        mat3[i] = 0;
    }

    for (int i = 0; i < N; i++)
    {
        for (int k = 0; k < N; k++)
        {
            __m512i vmat1 = _mm512_set1_epi64(mat1[i * N + k]);
            int j = 0;

            // Parcours contigu de la ligne k de mat2 et de la ligne i de mat3 par paquets de 8
            for (; j + 8 <= N; j += 8)
            {
                __m512i vmat2 = _mm512_loadu_si512((const void *)&mat2[k * N + j]);
                __m512i vmat3 = _mm512_loadu_si512((const void *)&mat3[i * N + j]);

                __m512i vprod = mul_epi64_avx512(vmat1, vmat2);
                vmat3 = _mm512_add_epi64(vmat3, vprod);

                _mm512_storeu_si512((void *)&mat3[i * N + j], vmat3);
            }

            // Reliquat scalaire si N n'est pas multiple de 8
            for (; j < N; j++)
            {
                mat3[i * N + j] = (int64_t)((uint64_t)mat3[i * N + j]
                                + (uint64_t)mat1[i * N + k] * (uint64_t)mat2[k * N + j]);
            }
        }
    }
}