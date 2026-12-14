#include "courbe.h"

/*
Fonction qui trace les 3 courbes de cycles CPU pour la matrice représenté en un tableau 1D.
*/
void tracer_courbe_tab1D()
{
    const char* gnuname = "plotingFile.txt";
    char command[512];

    FILE* f_plot = fopen(gnuname, "w");
    if (f_plot == NULL)
    {
        fprintf(stderr, "Impossible de creer le fichier %s.\n", gnuname);
        return;
    }

    fprintf(f_plot, "set title 'Comparaison des cycles CPU (Tableau 1D, int64_t)'\n");
    fprintf(f_plot, "set xlabel 'Taille N'\n");
    fprintf(f_plot, "set ylabel 'Cycles CPU (echelle log)'\n");
    fprintf(f_plot, "set grid\n");
    fprintf(f_plot, "set autoscale x\n");
    fprintf(f_plot, "set logscale y\n"); // Indispensable pour voir O(N^2) et O(N^3) ensemble
    fprintf(f_plot, "set key left top box\n");

    // Tracé des 3 courbes sur le même repère (séparées par des virgules)
    fprintf(f_plot,
            "plot 'data1D.txt' using 1:2 title 'Vecteur * Matrice' with linespoints lc rgb 'red' lw 2 pt 7, "
            "'data1D.txt' using 1:3 title 'Matrice * Vecteur' with linespoints lc rgb 'blue' lw 2 pt 5, "
            "'data1D.txt' using 1:4 title 'Matrice * Matrice' with linespoints lc rgb 'green' lw 2 pt 9\n");

    fclose(f_plot);

    // Lancement affichage
    snprintf(command, sizeof(command), "gnuplot -persist \"%s\" &", gnuname);
    system(command);
}

/*
Fonction qui trace les 3 courbes de cycles CPU pour la matrice représentée en un tableau 2D (int64_t**).
*/
void tracer_courbe_tab2D()
{
    const char* gnuname = "plotingFile2D.txt";
    char command[512];

    FILE* f_plot = fopen(gnuname, "w");
    if (f_plot == NULL)
    {
        fprintf(stderr, "Impossible de creer le fichier %s.\n", gnuname);
        return;
    }

    fprintf(f_plot, "set title 'Comparaison des cycles CPU (Tableau 2D, int64_t**)'\n");
    fprintf(f_plot, "set xlabel 'Taille N'\n");
    fprintf(f_plot, "set ylabel 'Cycles CPU (echelle log)'\n");
    fprintf(f_plot, "set grid\n");
    fprintf(f_plot, "set autoscale x\n");
    fprintf(f_plot, "set logscale y\n"); // Indispensable pour voir O(N^2) et O(N^3) ensemble
    fprintf(f_plot, "set key left top box\n");

    // Tracé des 3 courbes sur le même repère (séparées par des virgules)
    fprintf(f_plot,
            "plot 'data2D.txt' using 1:2 title 'Vecteur * Matrice' with linespoints lc rgb 'red' lw 2 pt 7, "
            "'data2D.txt' using 1:3 title 'Matrice * Vecteur' with linespoints lc rgb 'blue' lw 2 pt 5, "
            "'data2D.txt' using 1:4 title 'Matrice * Matrice' with linespoints lc rgb 'green' lw 2 pt 9\n");

    fclose(f_plot);

    // Lancement affichage
    snprintf(command, sizeof(command), "gnuplot -persist \"%s\" &", gnuname);
    system(command);
}

void tracer_courbe_tabStat()
{
    const char* gnuname = "plotingFileStat.txt";
    char command[512];

    FILE* f_plot = fopen(gnuname, "w");
    if (f_plot == NULL)
    {
        fprintf(stderr, "Impossible de creer le fichier %s.\n", gnuname);
        return;
    }

    fprintf(f_plot, "set title 'Comparaison des cycles CPU (Tableau Statique, int64_t**)'\n");
    fprintf(f_plot, "set xlabel 'Taille N'\n");
    fprintf(f_plot, "set ylabel 'Cycles CPU (echelle log)'\n");
    fprintf(f_plot, "set grid\n");
    fprintf(f_plot, "set autoscale x\n");
    fprintf(f_plot, "set logscale y\n"); // Indispensable pour voir O(N^2) et O(N^3) ensemble
    fprintf(f_plot, "set key left top box\n");

    // Tracé des 3 courbes sur le même repère (séparées par des virgules)
    fprintf(f_plot,
            "plot 'dataStat.txt' using 1:2 title 'Vecteur * Matrice' with linespoints lc rgb 'red' lw 2 pt 7, "
            "'dataStat.txt' using 1:3 title 'Matrice * Vecteur' with linespoints lc rgb 'blue' lw 2 pt 5, "
            "'dataStat.txt' using 1:4 title 'Matrice * Matrice' with linespoints lc rgb 'green' lw 2 pt 9\n");

    fclose(f_plot);

    // Lancement affichage
    snprintf(command, sizeof(command), "gnuplot -persist \"%s\" &", gnuname);
    system(command);
}

/*
Fonction qui trace les 3 courbes de cycles CPU pour AVX2
*/
void tracer_courbe_avx()
{
    const char* gnuname = "plotingFile_avx.txt";
    char command[512];

    FILE* f_plot = fopen(gnuname, "w");
    if (f_plot == NULL)
    {
        fprintf(stderr, "Impossible de creer le fichier %s.\n", gnuname);
        return;
    }

    fprintf(f_plot, "set title 'Comparaison des cycles CPU (Implementation AVX2, int64_t)'\n");
    fprintf(f_plot, "set xlabel 'Taille N'\n");
    fprintf(f_plot, "set ylabel 'Cycles CPU (echelle log)'\n");
    fprintf(f_plot, "set grid\n");
    fprintf(f_plot, "set autoscale x\n");
    fprintf(f_plot, "set logscale y\n");
    fprintf(f_plot, "set key left top box\n");

    // Tracé des 3 courbes AVX2 depuis dataAVX.txt
    fprintf(f_plot,
            "plot 'dataAVX.txt' using 1:2 title 'Vecteur * Matrice (AVX2)' with linespoints lc rgb 'red' lw 2 pt 7, "
            "'dataAVX.txt' using 1:3 title 'Matrice * Vecteur (AVX2)' with linespoints lc rgb 'blue' lw 2 pt 5, "
            "'dataAVX.txt' using 1:4 title 'Matrice * Matrice (AVX2)' with linespoints lc rgb 'green' lw 2 pt 9\n");

    fclose(f_plot);

    // Lancement affichage
    snprintf(command, sizeof(command), "gnuplot -persist \"%s\" &", gnuname);
    system(command);
}

/*
Fonction qui trace les 3 courbes de cycles CPU pour AVX-512
*/
void tracer_courbe_avx512()
{
    const char* gnuname = "plotingFile_avx512.txt";
    char command[512];

    FILE* f_plot = fopen(gnuname, "w");
    if (f_plot == NULL)
    {
        fprintf(stderr, "Impossible de creer le fichier %s.\n", gnuname);
        return;
    }

    fprintf(f_plot, "set title 'Comparaison des cycles CPU (Implementation AVX-512, int64_t)'\n");
    fprintf(f_plot, "set xlabel 'Taille N'\n");
    fprintf(f_plot, "set ylabel 'Cycles CPU (echelle log)'\n");
    fprintf(f_plot, "set grid\n");
    fprintf(f_plot, "set autoscale x\n");
    fprintf(f_plot, "set logscale y\n");
    fprintf(f_plot, "set key left top box\n");

    // Tracé des 3 courbes AVX-512 depuis dataAVX512.txt
    fprintf(f_plot,
            "plot 'dataAVX512.txt' using 1:2 title 'Vecteur * Matrice (AVX-512)' with linespoints lc rgb 'red' lw 2 pt 7, "
            "'dataAVX512.txt' using 1:3 title 'Matrice * Vecteur (AVX-512)' with linespoints lc rgb 'blue' lw 2 pt 5, "
            "'dataAVX512.txt' using 1:4 title 'Matrice * Matrice (AVX-512)' with linespoints lc rgb 'green' lw 2 pt 9\n");

    fclose(f_plot);

    // Lancement affichage
    snprintf(command, sizeof(command), "gnuplot -persist \"%s\" &", gnuname);
    system(command);
}