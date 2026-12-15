#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <time.h>

// Kernel CUDA 
__global__ void makeHistogram(const int* vecteur, int* histo, int numElements) 
{
    int i = blockDim.x * blockIdx.x + threadIdx.x;

    if (i < numElements) {

        int indice = vecteur[i];

        // Vérification des limites du tableau
        if (indice >= 0 && indice < numElements) {
            atomicAdd(&histo[indice], 1);
        }
    }
}


int main() {

    int result = EXIT_FAILURE;

    int numElements = 10;
    size_t size = (size_t)numElements * sizeof(int);

    // Pointeurs CPU
    int* vecteur = NULL;
    int* hysto = NULL;
    int* hystoCPU = NULL;

    // Pointeurs GPU
    int* d_vecteur = NULL;
    int* d_hysto = NULL;

    // Allocation mémoire CPU avec malloc
    vecteur = (int*)malloc(size);
    hysto = (int*)malloc(size);

    // Histogramme de référence calculé sur CPU
    hystoCPU = (int*)calloc(numElements, sizeof(int));

    if (vecteur == NULL || hysto == NULL || hystoCPU == NULL) {
        fprintf(stderr, "Erreur allocation mémoire CPU\n");
    }

    // Initialisation du vecteur
    srand(1);

    for (int i = 0; i < numElements; i++) {
        vecteur[i] = rand() % numElements;

        // Calcul de l'histogramme de référence
        hystoCPU[vecteur[i]]++;
    }

    // Allocation mémoire GPU
    cudaMalloc((void**)&d_vecteur, size);
    cudaMalloc((void**)&d_hysto, size);

    // Copie du vecteur CPU vers GPU
    cudaMemcpy(d_vecteur, vecteur, size, cudaMemcpyHostToDevice);

    // Initialisation de l'histogramme GPU à zéro
    cudaMemset(d_hysto, 0, size);

    // Configuration du kernel
    int threadsPerBlock = 256;

    int blocksPerGrid = (numElements + threadsPerBlock - 1) / threadsPerBlock;

    printf("Lancement du kernel : %d blocs de %d threads\n",
           blocksPerGrid, threadsPerBlock);

    // Exécution du kernel
    makeHistogram<<<blocksPerGrid, threadsPerBlock>>>(d_vecteur,d_hysto, numElements);

    // Vérification du lancement du kernel
    cudaGetLastError();

    // Attente de la fin d'exécution et vérification des erreurs
    cudaDeviceSynchronize();

    // Récupération du résultat GPU vers CPU
    cudaMemcpy(hysto, d_hysto, size, cudaMemcpyDeviceToHost);

    // Affichage du vecteur
    printf("\nVecteur :\n");

    for (int i = 0; i < numElements; i++) {
        printf("%d\t", vecteur[i]);
    }

    // Affichage de l'histogramme GPU
    printf("\n\nHistogramme GPU :\n");

    for (int i = 0; i < numElements; i++) {
        printf("%d : %d\t", i, hysto[i]);
    }

    // Vérification du résultat GPU par rapport au CPU
    printf("\n\nVerification des resultats :\n");

    for (int i = 0; i < numElements; i++) {

        if (hysto[i] != hystoCPU[i]) {
            fprintf(stderr,
                    "Erreur a l'indice %d : GPU = %d, CPU = %d\n",
                    i, hysto[i], hystoCPU[i]);
        }
    }

    printf("Test PASSED : les resultats sont identiques !\n");

   // Libération mémoire GPU
    if (d_vecteur != NULL) {
        cudaError_t err = cudaFree(d_vecteur);
        if (err != cudaSuccess) {
            fprintf(stderr, "Erreur cudaFree vecteur : %s\n",
                    cudaGetErrorString(err));
            result = EXIT_FAILURE;
        }
    }

    if (d_hysto != NULL) {
        cudaError_t err = cudaFree(d_hysto);
        if (err != cudaSuccess) {
            fprintf(stderr, "Erreur cudaFree histogramme : %s\n",
                    cudaGetErrorString(err));
            result = EXIT_FAILURE;
        }
    }

    // Libération mémoire CPU
    free(vecteur);
    free(hysto);
    free(hystoCPU);

    printf("\nFin du programme.\n");

    return result;
}
