#include "affichage.h"
#include "aleatoire.h"
#include "calcul.h"
#include "mesure.h"
#include "courbe.h"
#include "calcul_avx.h"
#include "mesure_avx.h"

/*
Comparer quand on utilise malloc et v[n] avec des options de compilation différentes
OBJDUMP pour lire l'éxécutable puis le rediriger dans un fichier texte
Notion de stride
Vérifier que l'on a les bons facteurs d'accélération en AVX
*/

/*
Partie Séquentielle
int main()
{
    // initialisation du seed
    srandom(time(NULL));

    // Déclaration des variables
    int64_t* vecteur = NULL;
    int64_t* matrice1 = NULL;
    int64_t* matrice2 = NULL;

    int64_t* vec = NULL;
    int64_t** mat = NULL;
    int64_t** mat1 = NULL;

    int64_t v1[N];
    int64_t m1[N][N];
    int64_t m2[N][N];

    // Vérification des allocations
    vecteur = gen_vector_rand();

    if(vecteur == NULL) 
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour vecteur\n");
        return 1;
    }

    matrice1 = gen_matrix_rand();

    if(matrice1 == NULL) 
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour matrice1\n");
        return 1;
    }

    matrice2 = gen_matrix_rand();

    if(matrice2 == NULL) 
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour matrice2\n");
        return 1;
    }

    vec = gen_vector_rand();

    if(vec == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour vec\n");
        return 1;
    }

    mat = gen_matrix_rand_2();

    if(mat == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour mat\n");
        return 1;
    }

    mat1 = gen_matrix_rand_2();
    if(mat1 == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire pour mat1\n");
        return 1;
    }

    gen_vector_rand_2(v1);
    gen_matrix_rand_3(m1);
    gen_matrix_rand_3(m2);

    printf("Nombres de cycles pour matrice = Tableau de taille %d:\n", N);
    printf("\n");

    // Calcul des cycles horloge
    double cycles_vec_mat = mesure_vec_mat(vecteur, matrice1);

    if (cycles_vec_mat < 0.0) {
        fprintf(stderr, "Erreur pendant la mesure cycles_vec_mat\n");
        return 1;
    }

    printf("Vecteur * Matrice : %.2f cycles en moyenne\n", cycles_vec_mat);

    double cycles_mat_vec = mesure_mat_vec(matrice1, vecteur);

    if(cycles_mat_vec < 0.0) 
    {
        fprintf(stderr, "Erreur pendant la mesure cycles_mat_vec\n");
        return 1;
    }

    printf("Matrice * Vecteur : %.2f cycles en moyenne\n", cycles_mat_vec);

    double cycles_mat_mat = mesure_mat_mat(matrice1, matrice2);

    if(cycles_mat_mat < 0.0) 
    {
        fprintf(stderr, "Erreur pendant la mesure cycles_mat_mat\n");
        return 1;
    }

    printf("Matrice * Matrice : %.2f cycles en moyenne\n", cycles_mat_mat);

    printf("\n");
    printf("Nombres de cycles pour matrice = Tableau * Tableau de taille %d * %d\n", N, N);
    printf("\n");

    double cycles_vec_mat_2 = mesure_vec_mat_2(vec, mat1);

    if (cycles_vec_mat_2 < 0.0) {
        fprintf(stderr, "Erreur pendant la mesure cycles_vec_mat_2\n");
        return 1;
    }

    printf("Vecteur * Matrice : %.2f cycles en moyenne\n", cycles_vec_mat_2);

    double cycles_mat_vec_2 = mesure_mat_vec_2(mat1, vec);

    if(cycles_mat_vec_2 < 0.0) 
    {
        fprintf(stderr, "Erreur pendant la mesure cycles_mat_vec_2\n");
        return 1;
    }

    printf("Matrice * vecteur : %.2f cycles en moyenne\n", cycles_mat_vec_2);

    double cycles_mat_mat_2 = mesure_mat_mat_2(mat, mat1);

    if(cycles_mat_mat_2 < 0.0) 
    {
        fprintf(stderr, "Erreur pendant la mesure\n");
        return 1;
    }

    printf("Matrice * Matrice : %.2f cycles en moyenne\n", cycles_mat_mat_2);

    printf("\n");
    printf("Nombres de cycles pour tableaux statique:\n");
    printf("\n");

    double cycles_vec_mat_3 = mesure_vec_mat_3(v1, m1);
    printf("Vecteur * Matrice : %.2f cycles en moyenne\n", cycles_vec_mat_3);

    double cycles_mat_vec_3 = mesure_mat_vec_3(v1, m2);
    printf("Matrice * Vecteur : %.2f cycles en moyenne\n", cycles_mat_vec_3);

    double cycles_mat_mat_3 = mesure_mat_mat_3(m1, m2);
    printf("Matrice * Matrice : %.2f cycles en moyenne\n", cycles_mat_mat_3);

    
    // Affichage courbe tableau 1D : écriture des mesures dans data1D.txt puis tracé
    FILE* f_data1D = fopen("data1D.txt", "a");
    if (f_data1D == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir data.txt\n");
    }
    else
    {
        fprintf(f_data1D, "%d\t%.2f\t%.2f\t%.2f\n", N, cycles_vec_mat, cycles_mat_vec, cycles_mat_mat);
        fclose(f_data1D);
        tracer_courbe_tab1D();
    }
    
    
    // Affichage courbe tableau 2D: écriture des mesures dans data2D.txt puis tracé
    FILE* f_data2D = fopen("data2D.txt", "a");
    if (f_data2D == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir data.txt\n");
    }
    else
    {
        fprintf(f_data2D, "%d\t%.2f\t%.2f\t%.2f\n", N, cycles_vec_mat_2, cycles_mat_vec_2, cycles_mat_mat_2);
        fclose(f_data2D);
        tracer_courbe_tab2D();
    }
        
    // Affichage courbe tableau statique: écriture des mesures dans dataStat.txt puis tracé
    FILE* f_dataStat = fopen("dataStat.txt", "a");
    if (f_dataStat == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir data.txt\n");
    }
    else
    {
        fprintf(f_dataStat, "%d\t%.2f\t%.2f\t%.2f\n", N, cycles_vec_mat_3, cycles_mat_vec_3, cycles_mat_mat_3);
        fclose(f_dataStat);
        tracer_courbe_tabStat();
    }
    

    // Désallocation mémoire
    free(vecteur);
    free(matrice1);
    free(matrice2);
    free(vec);

    for(int i = 0; i < N; i++)
    {
        free(mat[i]);
        free(mat1[i]);
    }
    free(mat);
    free(mat1);

    return 0;
}

*/

/*
Partie parallèle
*/
int main()
{
    srand((unsigned int)time(NULL));

    // Initialisation aléatoire des variables
    int64_t* v1 = gen_vector_rand();
    int64_t* m1 = gen_matrix_rand();
    int64_t* m2 = gen_matrix_rand();

    // Initialisation des variables AVX
    int64_t* v2_avx = calloc(N, sizeof(int64_t));
    int64_t* v3_avx = calloc(N, sizeof(int64_t));
    int64_t* m3_avx = calloc(N * N, sizeof(int64_t));

    // Initialisation des variables séquentielles
    int64_t* v2_seq = calloc(N, sizeof(int64_t));
    int64_t* v3_seq = calloc(N, sizeof(int64_t));
    int64_t* m3_seq = calloc(N * N, sizeof(int64_t));

    // Calcul en AVX
    vec_mat_avx(v1, m1, v2_avx);
    mat_vec_avx(m2, v2_avx, v3_avx);
    mat_mat_avx(m1, m2, m3_avx);

    // Calcul en séquentiel
    v2_seq = comp_vec_mat(v1, m1);
    v3_seq = comp_mat_vec(m2, v2_seq);
    m3_seq = comp_mat_mat(m1, m2);

    int ok = 1;
    ok &= verifier(v2_seq, v2_avx, "Vecteur * Matrice");
    ok &= verifier(v3_seq, v3_avx, "Matrice * Vecteur");
    ok &= verifier_2(m3_seq, m3_avx, "Matrice * Matrice");

    if(ok) 
    {
        printf("[OK] N=%d : Resultats AVX2 strictement identiques au sequentiel.\n", N);
    }

    double cycles_vec_mat_avx = mesure_vec_mat_avx(v2_avx, m3_avx);
    double cycles_mat_vec_avx = mesure_mat_vec_avx(m3_avx, v3_avx);
    double cycles_mat_mat_avx = mesure_mat_mat_avx(m2, m3_avx);

    printf("Mesures des opérations:\n");

    printf("Vecteur * Matrice = %.2f\n", cycles_vec_mat_avx);
    printf("Matrice * Vecteur = %.2f\n", cycles_mat_vec_avx);
    printf("Matrice * Matrice = %.2f\n", cycles_mat_mat_avx);

    
    // Enregistrement des données dataAVX.txt 
    FILE* f_data = fopen("dataAVX.txt", "a");
    if (f_data != NULL)
    {
        fprintf(f_data, "%d\t%.2f\t%.2f\t%.2f\n",
                N, cycles_vec_mat_avx, cycles_mat_vec_avx, cycles_mat_mat_avx);
        fclose(f_data);
    }
    else
    {
        fprintf(stderr, "Impossible d'ouvrir dataAVX.txt en ecriture.\n");
    }

    // Lancement de la courbe 1 fois
    if (N == 256)
    {
        tracer_courbe_avx();
    }
    

    int64_t* v2_avx512 = calloc(N, sizeof(int64_t));
    int64_t* v3_avx512 = calloc(N, sizeof(int64_t));
    int64_t* m3_avx512 = calloc(N * N, sizeof(int64_t));

    vec_mat_avx512(v1, m1, v2_avx512);
    mat_vec_avx512(m2, v2_avx512, v3_avx512);
    mat_mat_avx512(m1, m2, m3_avx512);

    int ok512 = 1;
    ok512 &= verifier(v2_seq, v2_avx512, "Vecteur * Matrice (AVX-512)");
    ok512 &= verifier(v3_seq, v3_avx512, "Matrice * Vecteur (AVX-512)");
    ok512 &= verifier_2(m3_seq, m3_avx512, "Matrice * Matrice (AVX-512)");

    if (ok512)
    {
        printf("[OK] N=%d : Resultats AVX-512 strictement identiques au sequentiel.\n", N);
    }

    double cycles_vec_mat_avx512 = mesure_vec_mat_avx512(v2_avx512, m3_avx512);
    double cycles_mat_vec_avx512 = mesure_mat_vec_avx512(m3_avx512, v3_avx512);
    double cycles_mat_mat_avx512 = mesure_mat_mat_avx512(m2, m3_avx512);

    printf("Mesures des operations AVX-512:\n");
    printf("Vecteur * Matrice = %.2f\n", cycles_vec_mat_avx512);
    printf("Matrice * Vecteur = %.2f\n", cycles_mat_vec_avx512);
    printf("Matrice * Matrice = %.2f\n", cycles_mat_mat_avx512);

    // Enregistrement des données dataAVX512.txt
    FILE* f_data512 = fopen("dataAVX512.txt", "a");
    if (f_data512 != NULL)
    {
        fprintf(f_data512, "%d\t%.2f\t%.2f\t%.2f\n",
                N, cycles_vec_mat_avx512, cycles_mat_vec_avx512, cycles_mat_mat_avx512);
        fclose(f_data512);
    }
    else
    {
        fprintf(stderr, "Impossible d'ouvrir dataAVX512.txt en ecriture.\n");
    }

    if (N == 256)
    {
        tracer_courbe_avx512();
    }

    free(v1); free(m1); free(m2);
    free(v2_avx); free(v3_avx); free(m3_avx);
    free(v2_seq); free(v3_seq); free(m3_seq);

    return 0;
}