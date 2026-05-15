#include <iostream>
#include <vector>
#include <omp.h>   // OpenMP library for parallel execution

using namespace std;

// =====================================================
// Sequential Bubble Sort
// =====================================================
void sequentialBubbleSort(vector<int> &arr) {

    int n = arr.size();

    // Outer loop for number of passes
    for (int i = 0; i < n - 1; i++) {

        // Inner loop for adjacent comparison
        for (int j = 0; j < n - i - 1; j++) {

            // Swap if elements are in wrong order
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// =====================================================
// Parallel Bubble Sort using Odd-Even Transposition
// =====================================================
void parallelBubbleSort(vector<int> &arr) {

    int n = arr.size();

    // Perform n phases
    for (int i = 0; i < n; i++) {

        // =========================================
        // Even Phase
        // Compare pairs:
        // (0,1), (2,3), (4,5) ...
        // =========================================
        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {

            // Swap adjacent elements if needed
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }

        // =========================================
        // Odd Phase
        // Compare pairs:
        // (1,2), (3,4), (5,6) ...
        // =========================================
        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {

            // Swap adjacent elements if needed
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int main() {

    int n;

    // Input size of array
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n), arr_copy;

    // Input array elements
    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Copy original array for parallel sorting
    arr_copy = arr;

    // =====================================================
    // Sequential Bubble Sort Timing
    // =====================================================

    double start = omp_get_wtime();

    sequentialBubbleSort(arr);

    double end = omp_get_wtime();

    // Print sequential sorted array
    cout << "\nSequential Sorted Array: ";

    for (int x : arr) {
        cout << x << " ";
    }

    cout << "\nTime (Sequential): "
         << (end - start)
         << " seconds\n";

    // =====================================================
    // Parallel Bubble Sort Timing
    // =====================================================

    start = omp_get_wtime();

    parallelBubbleSort(arr_copy);

    end = omp_get_wtime();

    // Print parallel sorted array
    cout << "\nParallel Sorted Array: ";

    for (int x : arr_copy) {
        cout << x << " ";
    }

    cout << "\nTime (Parallel): "
         << (end - start)
         << " seconds\n";

    return 0;
}

/*
=================================================
EXPLANATION FOR VIVA
=================================================

1. What is Bubble Sort?
-------------------------------------------------
Bubble Sort is a simple comparison-based sorting
algorithm.

Adjacent elements are compared and swapped
if they are in wrong order.

Largest element moves to the end
after each pass.

2. What is Sequential Bubble Sort?
-------------------------------------------------
Sorting is done using a single thread.

Each comparison and swap happens one after another.

3. What is Parallel Bubble Sort?
-------------------------------------------------
Parallel Bubble Sort uses OpenMP
to perform multiple comparisons simultaneously.

This implementation uses:
Odd-Even Transposition Sort.

4. What is Odd-Even Transposition Sort?
-------------------------------------------------
Sorting is divided into two phases:

Even Phase:
Compare pairs:
(0,1), (2,3), (4,5)

Odd Phase:
Compare pairs:
(1,2), (3,4), (5,6)

These comparisons are independent,
so they can run in parallel.

5. Why OpenMP is used?
-------------------------------------------------
OpenMP allows parallel execution using multiple threads.

#pragma omp parallel for
splits loop iterations among threads.

6. Why normal Bubble Sort cannot be parallelized directly?
-------------------------------------------------
In normal bubble sort,
swaps depend on previous swaps.

This creates dependency issues.

Odd-Even Transposition removes conflicts
by separating even and odd comparisons.

7. Time Complexity
-------------------------------------------------
Sequential Bubble Sort:
Worst Case = O(n^2)

Parallel Bubble Sort:
Still O(n^2) overall,
but execution becomes faster due to parallel threads.

8. Advantages of Parallel Bubble Sort
-------------------------------------------------
- Faster execution on multicore processors
- Better CPU utilization
- Demonstrates parallel computing concepts

9. Applications
-------------------------------------------------
- Educational purpose
- Parallel computing demonstration
- Small dataset sorting

10. Sample Input
-------------------------------------------------
Enter number of elements: 5

Enter elements:
5 2 4 1 3

11. Sample Output
-------------------------------------------------
Sequential Sorted Array:
1 2 3 4 5

Parallel Sorted Array:
1 2 3 4 5

*/