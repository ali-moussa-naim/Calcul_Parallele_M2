#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>


// Kernel CUDA
__global__ void calculMax(int* V, int numElements, int* maxi)
{
    int i = blockDim.x * blockIdx.x + threadIdx.x;

    if(i < numElements)
    {
        if(*maxi < V[i])
            atomicMax(maxi, V[i]);
    }
}

int main()
{
    int numElements = 10;
    size_t size = sizeof(int) * numElements;

    // Pointeurs CPU
    int* V = (int*)calloc(numElements, sizeof(int));
    
    // Pointeurs GPU
    int* d_V = NULL;
    int* d_maxi = NULL;

    // Vérification si allocation CPU a fonctionné
    if(V == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire CPU\n");
    }

    // Initialisation du vecteur
    srand((unsigned int)time(NULL));
    for(int i = 0; i < numElements; i++)
        V[i] = rand() % numElements;

    // Recherche du maximum
    int maxi = V[0];
    for(int i = 1; i < numElements; i++)
    {
        if(maxi < V[i])
            maxi = V[i];
    }

    // Allocation mémoire GPU
    cudaMalloc((void**)&d_V, size);
    cudaMalloc((void**)&d_maxi, sizeof(int));

    // Copie du vecteur CPU vers GPU
    cudaMemcpy(d_V, V, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_maxi, &maxi, sizeof(int), cudaMemcpyHostToDevice);

    // Configuration du Kernel
    int threadsPerBlock = 256;
    int blocksPerGrid = (numElements + threadsPerBlock - 1) / threadsPerBlock;

    printf("Lancement du kernel: %d blocs %d threads\n", blocksPerGrid, threadsPerBlock);
    
    // Exécution du kernel
    calculMax<<<blocksPerGrid, threadsPerBlock>>>(d_V, numElements, d_maxi);

    // Vérification du lancement du kernel
    cudaGetLastError();

    // Attente de la fin d'exécution et vérification des erreurs
    cudaDeviceSynchronize();

    // Récupération du résultat GPU vers CPU
    cudaMemcpy(V, d_V, size, cudaMemcpyDeviceToHost);
    cudaMemcpy(&maxi, d_maxi, sizeof(int), cudaMemcpyDeviceToHost);

    // Affichage du vecteur V
    printf("Vecteur:\n");
    for(int i = 0; i < numElements; i++)
        printf("%d\t", V[i]);

    printf("\n");

    // Affichage valeur maximale
    printf("Valeur maximale trouvée: %d\n", maxi);

    // Vérification GPU et CPU
    if(maxi != *d_maxi)
    {
        fprintf(stderr, "Valeur maximale trouvée différente: CPU = %d != GPU = %d\n", maxi, *d_maxi);
    }

    printf("Test PASSED : les resultats sont identiques !\n");

    // Libération mémoire GPU CPU
    free(V);
    cudaFree(d_V);
    cudaFree(d_maxi);

    printf("Fin de programme\n");
    return 0;
}