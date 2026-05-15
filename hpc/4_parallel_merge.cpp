#include <iostream>
#include <vector>
#include <omp.h>   // OpenMP library

using namespace std;

// =====================================================
// Function to merge two sorted halves
// =====================================================
void merge(vector<int>& arr, int left, int mid, int right) {

    // Size of left and right subarrays
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Temporary arrays
    vector<int> L(n1), R(n2);

    // Copy data into left temporary array
    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }

    // Copy data into right temporary array
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;

    // Merge temporary arrays back into original array
    while (i < n1 && j < n2) {

        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        }
        else {
            arr[k++] = R[j++];
        }
    }

    // Copy remaining elements of L[]
    while (i < n1) {
        arr[k++] = L[i++];
    }

    // Copy remaining elements of R[]
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

// =====================================================
// Sequential Merge Sort
// =====================================================
void sequentialMergeSort(vector<int>& arr, int left, int right) {

    // Base condition
    if (left >= right) {
        return;
    }

    // Find middle index
    int mid = left + (right - left) / 2;

    // Sort left half
    sequentialMergeSort(arr, left, mid);

    // Sort right half
    sequentialMergeSort(arr, mid + 1, right);

    // Merge sorted halves
    merge(arr, left, mid, right);
}

// =====================================================
// Parallel Merge Sort using OpenMP Sections
// =====================================================
void parallelMergeSort(vector<int>& arr,
                       int left,
                       int right,
                       int depth) {

    // Base condition
    if (left >= right) {
        return;
    }

    // Find middle index
    int mid = left + (right - left) / 2;

    // If depth becomes 0,
    // use sequential merge sort to reduce overhead
    if (depth <= 0) {
        sequentialMergeSort(arr, left, right);
        return;
    }

    // Parallel execution of left and right halves
    #pragma omp parallel sections
    {

        // Section 1 -> Left half
        #pragma omp section
        {
            parallelMergeSort(arr, left, mid, depth - 1);
        }

        // Section 2 -> Right half
        #pragma omp section
        {
            parallelMergeSort(arr, mid + 1, right, depth - 1);
        }
    }

    // Merge sorted halves
    merge(arr, left, mid, right);
}

int main() {

    int n;

    // Input number of elements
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
    // Sequential Merge Sort Timing
    // =====================================================

    double start = omp_get_wtime();

    sequentialMergeSort(arr, 0, n - 1);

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
    // Parallel Merge Sort Timing
    // =====================================================

    start = omp_get_wtime();

    // Depth controls parallel recursion level
    parallelMergeSort(arr_copy, 0, n - 1, 3);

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

1. What is Merge Sort?
-------------------------------------------------
Merge Sort is a Divide and Conquer sorting algorithm.

It divides the array into smaller parts,
sorts them recursively,
and then merges them.

2. Steps of Merge Sort
-------------------------------------------------
Step 1:
Divide array into two halves

Step 2:
Recursively sort both halves

Step 3:
Merge sorted halves

3. What is the merge() function?
-------------------------------------------------
merge() combines two already sorted subarrays
into one sorted array.

4. What is Sequential Merge Sort?
-------------------------------------------------
Sorting is performed using a single thread.

Recursive calls execute one after another.

5. What is Parallel Merge Sort?
-------------------------------------------------
Parallel Merge Sort uses OpenMP sections
to sort left and right halves simultaneously.

6. What is #pragma omp parallel sections?
-------------------------------------------------
It divides independent tasks among threads.

Here:
- One thread sorts left half
- Another thread sorts right half

Both execute in parallel.

7. Why depth parameter is used?
-------------------------------------------------
Too much parallel recursion creates overhead.

Depth limits number of parallel recursive calls.

When depth becomes 0,
algorithm switches to sequential merge sort.

8. Time Complexity
-------------------------------------------------
Best, Average, Worst Case:
O(n log n)

9. Space Complexity
-------------------------------------------------
O(n)

Extra temporary arrays are used during merging.

10. Advantages of Parallel Merge Sort
-------------------------------------------------
- Faster execution on multicore processors
- Efficient for large datasets
- Better performance than bubble sort

11. Applications
-------------------------------------------------
- Large data sorting
- External sorting
- Database systems
- Parallel computing

12. Sample Input
-------------------------------------------------
Enter number of elements: 6

Enter elements:
8 3 5 1 9 2

13. Sample Output
-------------------------------------------------
Sequential Sorted Array:
1 2 3 5 8 9

Parallel Sorted Array:
1 2 3 5 8 9

*/