#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <time.h>


// Kernel CUDA
__global__ void sumVector(int* V, int numElements, int* res)
{
    int i = blockDim.x * blockIdx.x + threadIdx.x;
    int nb_somme = 5;

    if(i < nb_somme)
    {
        atomicAdd(res, V[i]);
    }
}

int main()
{
    int numElements = 10;
    size_t size = sizeof(int) * numElements;

    // Pointeurs CPU
    int* V = (int*)malloc(sizeof(int) * numElements);
    int res = 0;
    int h_res = 0;

    // Pointeurs GPU
    int* d_V = NULL;
    int* d_res = NULL;
    

    // vérification si allocation CPU a fonctionné
    if(V == NULL)
    {
        fprintf(stderr, "Allocation du vecteur V a échoué\n");
    }

    // Initialisation du vecteur
    srand((unsigned int)time(NULL));
    for(int i = 0; i < numElements; i++)
        V[i] = rand() % numElements;

    // Somme des éléments de V
    for(int i = 0; i < numElements; i++)
        res += V[i];

    // Allocation mémoire GPU
    cudaMalloc((void**)&d_V, size);
    cudaMalloc((void**)&d_res, sizeof(int));

    // Copie du vecteur CPU vers GPU & initialisation de res GPU
    cudaMemcpy(d_V, V, size, cudaMemcpyHostToDevice);
    cudaMemset(d_res, 0, sizeof(int));

    // Configuration du Kernel
    int threadsPerBlock = 256;
    int blocksPerGrid = (numElements + threadsPerBlock - 1) / threadsPerBlock;

    printf("Lancement du kernel: %d blocs %d threads\n", blocksPerGrid, threadsPerBlock);

    // Exécution du Kernel
    sumVector<<<blocksPerGrid, threadsPerBlock>>>(d_V, numElements, d_res);

    // Vérification du lancement du kernel
    cudaGetLastError();

    // Attente de la fin d'exécution et vérification des erreurs
    cudaDeviceSynchronize();

    // Copie du résultat GPU vers CPU
    cudaMemcpy(&h_res, d_res, sizeof(int), cudaMemcpyDeviceToHost);

    // Affichage du vecteur
    printf("Vecteur:\n");
    for(int i = 0; i < numElements; i++)
        printf("%d\t", V[i]);

    printf("\n");

    // Résultat obtenue de la somme du vecteur
    printf("Somme obtenue = %d\n", h_res);

    // Vérification GPU et CPU
    if(res != h_res)
    {
        fprintf(stderr, "Somme trouvée: GPU = %d != CPU = %d", h_res, res);
        return EXIT_FAILURE;
    }

    printf("Test PASSED : les resultats sont identiques !\n");

    // Libération mémoire GPU CPU
    free(V);
    cudaFree(d_V);
    cudaFree(d_res);

    printf("Fin de programme\n");

    return 0;
}