#include <iostream>
#include <cuda_runtime.h>   // CUDA runtime library

using namespace std;

// =====================================================
// CUDA Kernel Function for Vector Addition
// =====================================================
// __global__ means this function runs on GPU
__global__ void vectorAdd(int *A, int *B, int *C, int n) {

    // Calculate global thread index
    int i = threadIdx.x + blockIdx.x * blockDim.x;

    // Check boundary condition
    if (i < n) {

        // Add corresponding elements
        C[i] = A[i] + B[i];
    }
}

int main() {

    int n;

    // Input vector size
    cout << "Enter size of vectors: ";
    cin >> n;

    // =====================================================
    // Host Memory Allocation (CPU Memory)
    // =====================================================

    int *h_A = new int[n];
    int *h_B = new int[n];
    int *h_C = new int[n];

    // Input elements of vector A
    cout << "Enter elements of A:\n";

    for (int i = 0; i < n; i++) {
        cin >> h_A[i];
    }

    // Input elements of vector B
    cout << "Enter elements of B:\n";

    for (int i = 0; i < n; i++) {
        cin >> h_B[i];
    }

    // =====================================================
    // Device Memory Allocation (GPU Memory)
    // =====================================================

    int *d_A, *d_B, *d_C;

    cudaMalloc((void**)&d_A, n * sizeof(int));
    cudaMalloc((void**)&d_B, n * sizeof(int));
    cudaMalloc((void**)&d_C, n * sizeof(int));

    // =====================================================
    // Copy data from CPU to GPU
    // =====================================================

    cudaMemcpy(d_A, h_A,
               n * sizeof(int),
               cudaMemcpyHostToDevice);

    cudaMemcpy(d_B, h_B,
               n * sizeof(int),
               cudaMemcpyHostToDevice);

    // =====================================================
    // Kernel Launch Configuration
    // =====================================================

    int blockSize = 256;

    // Calculate number of blocks required
    int gridSize = (n + blockSize - 1) / blockSize;

    // Launch CUDA kernel
    vectorAdd<<<gridSize, blockSize>>>(d_A, d_B, d_C, n);

    // Wait for GPU execution to complete
    cudaDeviceSynchronize();

    // =====================================================
    // Error Handling
    // =====================================================

    cudaError_t err = cudaGetLastError();

    if (err != cudaSuccess) {

        cout << "CUDA Error: "
             << cudaGetErrorString(err)
             << endl;

        return 1;
    }

    // =====================================================
    // Copy result from GPU back to CPU
    // =====================================================

    cudaMemcpy(h_C, d_C,
               n * sizeof(int),
               cudaMemcpyDeviceToHost);

    // =====================================================
    // Display Result
    // =====================================================

    cout << "\nResultant vector:\n";

    for (int i = 0; i < n; i++) {
        cout << h_C[i] << " ";
    }

    cout << endl;

    // =====================================================
    // Free GPU Memory
    // =====================================================

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    // =====================================================
    // Free CPU Memory
    // =====================================================

    delete[] h_A;
    delete[] h_B;
    delete[] h_C;

    return 0;
}

/*
=================================================
EXPLANATION FOR VIVA
=================================================

1. What is CUDA?
-------------------------------------------------
CUDA (Compute Unified Device Architecture)
is NVIDIA's parallel computing platform.

It allows execution of programs on GPU.

2. What does this program do?
-------------------------------------------------
This program performs vector addition using GPU.

Formula:
C[i] = A[i] + B[i]

3. What is a Kernel Function?
-------------------------------------------------
A kernel is a function executed on GPU.

__global__ keyword indicates
that the function runs on device (GPU)
and is called from host (CPU).

4. What is threadIdx.x?
-------------------------------------------------
threadIdx.x gives thread number
inside a block.

5. What is blockIdx.x?
-------------------------------------------------
blockIdx.x gives block number in grid.

6. What is blockDim.x?
-------------------------------------------------
blockDim.x gives number of threads
inside one block.

7. Formula for Global Index
-------------------------------------------------
i = threadIdx.x + blockIdx.x * blockDim.x

This gives unique index for every thread.

8. What is cudaMalloc()?
-------------------------------------------------
cudaMalloc() allocates memory on GPU.

9. What is cudaMemcpy()?
-------------------------------------------------
cudaMemcpy() copies data between
CPU memory and GPU memory.

Types used:
- cudaMemcpyHostToDevice
- cudaMemcpyDeviceToHost

10. Why cudaDeviceSynchronize() is used?
-------------------------------------------------
It waits until all GPU threads
finish execution.

11. What is gridSize?
-------------------------------------------------
gridSize determines number of blocks needed.

Formula:
gridSize = (n + blockSize - 1) / blockSize

12. Advantages of GPU Computing
-------------------------------------------------
- Massive parallelism
- Faster computation
- Efficient for large datasets
- High performance

13. Applications of CUDA
-------------------------------------------------
- Machine Learning
- Image Processing
- Scientific Simulations
- Deep Learning
- Gaming

14. Sample Input
-------------------------------------------------
Enter size of vectors: 5

Enter elements of A:
1 2 3 4 5

Enter elements of B:
5 4 3 2 1

15. Sample Output
-------------------------------------------------
Resultant vector:
6 6 6 6 6

16. Compilation Command
-------------------------------------------------
nvcc filename.cu -o output

Run:
./output

*/