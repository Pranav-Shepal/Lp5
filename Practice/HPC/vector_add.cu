#include <iostream>
#include <cstdlib>
#include <cuda_runtime.h>
#include <ctime>

using namespace std;

// CPU Function
void cpuAdd(int *A, int *B, int *C, int N)
{
    for (int i = 0; i < N; i++)
    {
        C[i] = A[i] + B[i];
    }
}

// GPU Kernel
__global__ void gpuAdd(int *A, int *B, int *C, int N)
{
    int i = threadIdx.x + blockIdx.x * blockDim.x;

    if (i < N)
    {
        C[i] = A[i] + B[i];
    }
}

int main()
{
    int N = 1000000;

    int size = N * sizeof(int);

    int *A, *B, *C, *D;
    int *d_A, *d_B, *d_C;

    // CPU Memory
    A = (int*)malloc(size);
    B = (int*)malloc(size);
    C = (int*)malloc(size);
    D = (int*)malloc(size);

    // Initialize
    for (int i = 0; i < N; i++)
    {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }

    // CPU Execution
    clock_t start = clock();

    cpuAdd(A, B, C, N);

    clock_t end = clock();

    float cpuTime = (float)(end - start) / CLOCKS_PER_SEC;

    // GPU Memory
    cudaMalloc(&d_A, size);
    cudaMalloc(&d_B, size);
    cudaMalloc(&d_C, size);

    // Copy CPU -> GPU
    cudaMemcpy(d_A, A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, size, cudaMemcpyHostToDevice);

    // GPU Execution
    int threads = 256;

    int blocks = (N + threads - 1) / threads;

    start = clock();

    gpuAdd<<<blocks, threads>>>(d_A, d_B, d_C, N);

    cudaDeviceSynchronize();

    cudaMemcpy(D, d_C, size, cudaMemcpyDeviceToHost);

    end = clock();

    float gpuTime = (float)(end - start) / CLOCKS_PER_SEC;

    cout << "\nCPU Time: " << cpuTime;
    cout << "\nGPU Time: " << gpuTime;
    cout << "\nSpeedup: " << cpuTime / gpuTime << endl;

    // Free Memory
    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    free(A);
    free(B);
    free(C);
    free(D);

    return 0;
}