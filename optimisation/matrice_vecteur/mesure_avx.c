#include "mesure_avx.h"

/*
Calcule le nombre de cycles CPU pour Vecteur * Matrice en AVX2
*/
double mesure_vec_mat_avx(int64_t* vecteur, int64_t* matrice)
{
    unsigned long long int START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        vec_mat_avx(vecteur, matrice, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            vec_mat_avx(vecteur, matrice, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}

/*
Calcule le nombre de cycles CPU pour Matrice * Vecteur en AVX2
*/
double mesure_mat_vec_avx(int64_t* matrice, int64_t* vecteur)
{
    unsigned long long START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        mat_vec_avx(matrice, vecteur, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            mat_vec_avx(matrice, vecteur, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}

/*
Calcule le nombre de cycles CPU pour Matrice * Matrice en AVX2
*/
double mesure_mat_mat_avx(int64_t* matrice1, int64_t* matrice2)
{
    unsigned long long START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N * N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        mat_mat_avx(matrice1, matrice2, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            mat_mat_avx(matrice1, matrice2, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}

/*
Calcule le nombre de cycles CPU pour Vecteur * Matrice en AVX512
*/
double mesure_vec_mat_avx512(int64_t* vecteur, int64_t* matrice)
{
    unsigned long long int START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        vec_mat_avx512(vecteur, matrice, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            vec_mat_avx512(vecteur, matrice, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}

/*
Calcule le nombre de cycles CPU pour Matrice * Vecteur en AVX512
*/
double mesure_mat_vec_avx512(int64_t* matrice, int64_t* vecteur)
{
    unsigned long long START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        mat_vec_avx512(matrice, vecteur, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            mat_vec_avx512(matrice, vecteur, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}

/*
Calcule le nombre de cycles CPU pour Matrice * Matrice en AVX512
*/
double mesure_mat_mat_avx512(int64_t* matrice1, int64_t* matrice2)
{
    unsigned long long START, STOP;
    unsigned long long cycles;
    unsigned long long min_cycles;
    long double somme_min = 0.0L;

    int64_t* res = (int64_t*)calloc(N * N, sizeof(int64_t));
    if (res == NULL)
        return -1.0;

    // Chauffage des caches
    for (int i = 0; i < NWARMUP; i++) 
    {
        mat_mat_avx512(matrice1, matrice2, res);
    }

    // Mesures sur plusieurs échantillons
    for (int s = 0; s < NSAMPLE; s++) 
    {
        min_cycles = ~0ULL;

        for (int i = 0; i < NTEST; i++) 
        {
            STAMP(START);

            mat_mat_avx512(matrice1, matrice2, res);

            STAMP(STOP);

            cycles = STOP - START;

            if (cycles < min_cycles)
                min_cycles = cycles;
        }

        somme_min += (long double)min_cycles;
    }

    free(res);

    return (double)(somme_min / NSAMPLE);
}