#include "courbe_avx.h"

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