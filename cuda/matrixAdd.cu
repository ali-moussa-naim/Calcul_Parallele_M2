#include <stdio.h>

// For the CUDA runtime routines (prefixed with "cuda_")
#include <cuda_runtime.h>

#include <helper_cuda.h>

__global__ void matrixAdd(float* m1, float* m2, float* m3, int numElements)
{
    int i = blockDim.x * blockIdx.x + threadIdx.x;
    int j = blockDim.y * blockIdx.y + threadIdx.y;
    if(i < numElements)
    {
        if(j < numElements)
        {
            m3[i * numElements + j] = m1[i * numElements + j] + m2[i * numElements + j];
        }
    }
}

int main()
{
  // Error code to check return values for CUDA calls
  cudaError_t err = cudaSuccess;

  // Print the matrix length to be used, and compute its size
  int numElements = 5000;
  size_t size = numElements * numElements * sizeof(float);
  printf("[Vector addition of %d elements]\n", numElements);

    // Allocate the host input matrix A
  float *h_A = (float *)malloc(size);

  // Allocate the host input matrix B
  float *h_B = (float *)malloc(size);

  // Allocate the host output matrix C
  float *h_C = (float *)malloc(size);

  // Timing
  cudaEvent_t start, stop;
  cudaEventCreate(&start);
  cudaEventCreate(&stop);

  // Verify that allocations succeeded
  if (h_A == NULL || h_B == NULL || h_C == NULL) {
    fprintf(stderr, "Failed to allocate host vectors!\n");
    exit(EXIT_FAILURE);
  }

  // Initialize the host input vectors
  for (int i = 0; i < numElements; ++i) 
  {
    for(int j = 0; j < numElements; j++)
    {
        h_A[i * numElements + j] = rand() / (float)RAND_MAX;
        h_B[i * numElements + j] = rand() / (float)RAND_MAX;
    }
  }

  // Allocate the device input matrix A
  float *d_A = NULL;
  err = cudaMalloc((void **)&d_A, size);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to allocate device vector A (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Allocate the device input matrix B
  float *d_B = NULL;
  err = cudaMalloc((void **)&d_B, size);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to allocate device vector B (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Allocate the device output matrix C
  float *d_C = NULL;
  err = cudaMalloc((void **)&d_C, size);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to allocate device vector C (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Copy the host input matrix A and B in host memory to the device input
  // matrix in
  // device memory
  printf("Copy input data from the host memory to the CUDA device\n");
  err = cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);

  if (err != cudaSuccess) {
    fprintf(stderr,
            "Failed to copy vector A from host to device (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  err = cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

  if (err != cudaSuccess) {
    fprintf(stderr,
            "Failed to copy vector B from host to device (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Launch the matrix Add CUDA Kernel
  dim3 threadsPerBlock(16, 16);
  dim3 blocksPerGrid((numElements + threadsPerBlock.x - 1) / threadsPerBlock.x,
                        (numElements + threadsPerBlock.y - 1) / threadsPerBlock.y);
  printf("CUDA kernel launch with %d x %d blocks of %d x %d threads\n", 
    blocksPerGrid.x, blocksPerGrid.y,
    threadsPerBlock.x, threadsPerBlock.y);
  cudaEventRecord(start);  // Start timing
  matrixAdd<<<blocksPerGrid, threadsPerBlock>>>(d_A, d_B, d_C, numElements);
  err = cudaGetLastError();
  //cudaEventRecord(stop);   // Stop timing

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to launch matrixAdd kernel (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Copy the device result matrix in device memory to the host result vector
  // in host memory.
  printf("Copy output data from the CUDA device to the host memory\n");
  err = cudaMemcpy(h_C, d_C, size, cudaMemcpyDeviceToHost);

  // Computes the elapsed time between the two events
  cudaEventRecord(stop);
  cudaEventSynchronize(stop);
//  cudaEventRecord(stop);
  float milliseconds = 0;
  cudaEventElapsedTime(&milliseconds, start, stop);
  printf("Elapsed time: %f ms\n",milliseconds);

  if (err != cudaSuccess) {
    fprintf(stderr,
            "Failed to copy matrix C from device to host (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Verify that the result matrix is correct
  for (int i = 0; i < numElements; ++i) 
  {
    for(int j = 0; j < numElements; j++)
    {
      if (fabs(h_A[i * numElements + j] + h_B[i * numElements + j] - h_C[i * numElements + j]) > 1e-5) 
      {
        fprintf(stderr, "Result verification failed at element %d!\n", i);
        exit(EXIT_FAILURE);
      }
    }

  }

  printf("Test PASSED\n");

  // Free device global memory
  err = cudaFree(d_A);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to free device matrix A (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  err = cudaFree(d_B);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to free device matrix B (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  err = cudaFree(d_C);

  if (err != cudaSuccess) {
    fprintf(stderr, "Failed to free device matrix C (error code %s)!\n",
            cudaGetErrorString(err));
    exit(EXIT_FAILURE);
  }

  // Free host memory
  free(h_A);
  free(h_B);
  free(h_C);

  printf("Done\n");
  return 0;  
}