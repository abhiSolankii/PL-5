#include <iostream>
#include <cuda_runtime.h>   // CUDA runtime library

using namespace std;

// =====================================================
// CUDA Kernel for Matrix Multiplication
// =====================================================
// Each thread calculates one element of result matrix C
__global__ void matrixMul(int *A,
                          int *B,
                          int *C,
                          int rowsA,
                          int colsA,
                          int colsB) {

    // Calculate row index
    int row = blockIdx.y * blockDim.y + threadIdx.y;

    // Calculate column index
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    // Check matrix boundary
    if (row < rowsA && col < colsB) {

        int sum = 0;

        // Perform multiplication for one element
        for (int k = 0; k < colsA; k++) {

            sum += A[row * colsA + k] *
                   B[k * colsB + col];
        }

        // Store result in matrix C
        C[row * colsB + col] = sum;
    }
}

int main() {

    int rowsA, colsA;
    int rowsB, colsB;

    // =====================================================
    // Input Matrix Dimensions
    // =====================================================

    cout << "Enter rows and columns of Matrix A: ";
    cin >> rowsA >> colsA;

    cout << "Enter rows and columns of Matrix B: ";
    cin >> rowsB >> colsB;

    // Matrix multiplication condition check
    if (colsA != rowsB) {

        cout << "Matrix multiplication not possible!"
             << endl;

        return 0;
    }

    // =====================================================
    // Calculate matrix sizes
    // =====================================================

    int sizeA = rowsA * colsA;
    int sizeB = rowsB * colsB;
    int sizeC = rowsA * colsB;

    // =====================================================
    // Host Memory Allocation (CPU Memory)
    // =====================================================

    int *h_A = new int[sizeA];
    int *h_B = new int[sizeB];
    int *h_C = new int[sizeC];

    // =====================================================
    // Input Matrix Elements
    // =====================================================

    cout << "Enter elements of Matrix A:\n";

    for (int i = 0; i < sizeA; i++) {
        cin >> h_A[i];
    }

    cout << "Enter elements of Matrix B:\n";

    for (int i = 0; i < sizeB; i++) {
        cin >> h_B[i];
    }

    // =====================================================
    // Device Memory Allocation (GPU Memory)
    // =====================================================

    int *d_A, *d_B, *d_C;

    cudaMalloc((void**)&d_A, sizeA * sizeof(int));
    cudaMalloc((void**)&d_B, sizeB * sizeof(int));
    cudaMalloc((void**)&d_C, sizeC * sizeof(int));

    // =====================================================
    // Copy data from CPU to GPU
    // =====================================================

    cudaMemcpy(d_A,
               h_A,
               sizeA * sizeof(int),
               cudaMemcpyHostToDevice);

    cudaMemcpy(d_B,
               h_B,
               sizeB * sizeof(int),
               cudaMemcpyHostToDevice);

    // =====================================================
    // Define CUDA Grid and Block Dimensions
    // =====================================================

    // Block size = 16 x 16 threads
    dim3 blockSize(16, 16);

    // Calculate required number of blocks
    dim3 gridSize(
        (colsB + blockSize.x - 1) / blockSize.x,
        (rowsA + blockSize.y - 1) / blockSize.y
    );

    // =====================================================
    // Launch CUDA Kernel
    // =====================================================

    matrixMul<<<gridSize, blockSize>>>(
        d_A,
        d_B,
        d_C,
        rowsA,
        colsA,
        colsB
    );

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
    // Copy Result from GPU to CPU
    // =====================================================

    cudaMemcpy(h_C,
               d_C,
               sizeC * sizeof(int),
               cudaMemcpyDeviceToHost);

    // =====================================================
    // Display Result Matrix
    // =====================================================

    cout << "\nResultant Matrix C:\n";

    for (int i = 0; i < rowsA; i++) {

        for (int j = 0; j < colsB; j++) {

            cout << h_C[i * colsB + j] << " ";
        }

        cout << endl;
    }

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

1. What does this program do?
-------------------------------------------------
This program performs matrix multiplication
using CUDA GPU programming.

Formula:
C[i][j] = Σ A[i][k] * B[k][j]

2. Condition for Matrix Multiplication
-------------------------------------------------
Number of columns of Matrix A
must be equal to
number of rows of Matrix B.

colsA == rowsB

3. What is CUDA?
-------------------------------------------------
CUDA (Compute Unified Device Architecture)
is NVIDIA's parallel computing platform
for GPU programming.

4. What is a CUDA Kernel?
-------------------------------------------------
A CUDA kernel is a function
executed on GPU.

__global__ keyword indicates
that function runs on GPU
and is called from CPU.

5. How parallelism works here?
-------------------------------------------------
Each GPU thread computes
one element of resultant matrix C.

Different matrix elements
are computed simultaneously.

6. Formula for Thread Position
-------------------------------------------------
Row Index:
row = blockIdx.y * blockDim.y + threadIdx.y

Column Index:
col = blockIdx.x * blockDim.x + threadIdx.x

7. What is dim3?
-------------------------------------------------
dim3 is CUDA datatype used
for defining:
- block dimensions
- grid dimensions

8. Why block size is 16x16?
-------------------------------------------------
16x16 = 256 threads per block.

This is efficient for many GPUs
and provides good parallel performance.

9. What is cudaMalloc()?
-------------------------------------------------
Allocates memory on GPU.

10. What is cudaMemcpy()?
-------------------------------------------------
Copies data between:
- CPU memory
- GPU memory

11. What is cudaDeviceSynchronize()?
-------------------------------------------------
Waits until all GPU threads
finish execution.

12. Advantages of GPU Matrix Multiplication
-------------------------------------------------
- Massive parallel execution
- Faster computation
- Efficient for large matrices
- High throughput

13. Applications
-------------------------------------------------
- Machine Learning
- Neural Networks
- Scientific Simulations
- Graphics Processing
- Image Processing

14. Time Complexity
-------------------------------------------------
Time Complexity:
O(rowsA * colsA * colsB)

15. Sample Input
-------------------------------------------------
Enter rows and columns of Matrix A:
2 2

Enter rows and columns of Matrix B:
2 2

Enter elements of Matrix A:
1 2
3 4

Enter elements of Matrix B:
5 6
7 8

16. Sample Output
-------------------------------------------------
Resultant Matrix C:
19 22
43 50

17. Compilation Command
-------------------------------------------------
nvcc filename.cu -o output

Run:
./output

*/