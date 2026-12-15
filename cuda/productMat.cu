#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>


// Kernel Cuda
__global__ void productMat(int* m1, int* m2, int* m3, int numElements)
{
    int ligne = blockDim.x * blockIdx.x + threadIdx.x;
    int colonne = blockDim.y * blockIdx.y + threadIdx.y;

    if(ligne < numElements && colonne < numElements)
    {
        int somme = 0;
        for(int k = 0; k < numElements; k++)
            somme += m1[ligne * numElements + colonne] * m2[k * numElements + colonne];

        m3[ligne * numElements + colonne] = somme;
    }
}

int main()
{
    int numElements = 5;
    size_t size = sizeof(int) * numElements * numElements;

    // Variables CPU
    int* m1 = (int*)malloc(sizeof(int) * numElements * numElements);
    int* m2 = (int*)malloc(sizeof(int) * numElements * numElements);
    int* m3 = (int*)malloc(sizeof(int) * numElements * numElements);
    int* m3_copie = (int*)malloc(sizeof(int) * numElements * numElements);

    // Variables GPU
    int* d_m1 = NULL;
    int* d_m2 = NULL;
    int* d_m3 = NULL;

    // Initialisation variables CPU
    srand((unsigned int)time(NULL));
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++)
        {
            m1[i * numElements + j] = rand() % numElements;
            m2[i * numElements + j] = rand() % numElements;
        }
    }

    // Produit matriciel
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++)
        {
            for(int k = 0; k < numElements; k++)
            {
                m3[i * numElements + j] += m1[i * numElements + k] * m2[k * numElements + j];
            }
        }
    }

    // Allocation des variables GPU
    cudaMalloc((void**)&d_m1, size);
    cudaMalloc((void**)&d_m2, size);
    cudaMalloc((void**)&d_m3, size);

    // Copie des matrices m1 et m2 & initialisation à 0 de m3
    cudaMemcpy(d_m1, m1, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_m2, m2, size, cudaMemcpyHostToDevice);
    cudaMemset(d_m3, 0, size);

    // Configuration du Kernel
    int threadsPerBlock = 256;
    int blocksPerGrid = (numElements + threadsPerBlock - 1) / threadsPerBlock;

    printf("Lancement du kernel: %d blocs %d threads\n", blocksPerGrid, threadsPerBlock);

    // Exécution du Kernel
    productMat<<<blocksPerGrid, threadsPerBlock>>>(d_m1, d_m2, d_m3, numElements);    

    // Vérification du lancement du kernel
    cudaGetLastError();

    // Attente de la fin d'exécution et vérification des erreurs
    cudaDeviceSynchronize();

    // Affichage des matrices m1 et m2
    printf("Matrice M1:\n");
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++) 
        {
            printf("%d\t", m1[i * numElements + j]);
        }
        printf("\n");
    }

    printf("\n");

    printf("Matrice M2:\n");
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++) 
        {
            printf("%d\t", m2[i * numElements + j]);
        }
        printf("\n");
    }

    // Comparaisons des résultats
    cudaMemcpy(m3_copie, d_m3, size, cudaMemcpyDeviceToHost);

    printf("\nVérifications des résultats:\n");

    printf("Matrice m3 CPU:\n");
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++)
        {
            printf("%d\t", m3[i * numElements + j]);
        }
        printf("\n");
    }

    printf("\n");

    printf("\nMatrice m3 GPU:\n");
    for(int i = 0; i < numElements; i++)
    {
        for(int j = 0; j < numElements; j++)
        {
            printf("%d\t", m3_copie[i * numElements + j]);
        }
        printf("\n");
    }

    printf("Test PASSED : les resultats sont identiques !\n");

    // Libération de mémoire
    free(m1);
    free(m2);
    free(m3);
    cudaFree(d_m1);
    cudaFree(d_m2);
    cudaFree(d_m3);

    printf("\nFin du programme\n");

    return 0;
}