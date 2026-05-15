#include <iostream>
#include <vector>
#include <omp.h>      // OpenMP library
#include <climits>    // For INT_MAX and INT_MIN

using namespace std;

int main() {

    int n;

    // Input number of elements
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    // Input array elements
    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Variables for computations
    int min_val = INT_MAX;
    int max_val = INT_MIN;

    long long sum = 0;

    // Start execution timer
    double start = omp_get_wtime();

    // =====================================================
    // Parallel computation using OpenMP reduction
    // =====================================================

    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for (int i = 0; i < n; i++) {

        // Find minimum value
        if (arr[i] < min_val) {
            min_val = arr[i];
        }

        // Find maximum value
        if (arr[i] > max_val) {
            max_val = arr[i];
        }

        // Calculate sum
        sum += arr[i];
    }

    // End execution timer
    double end = omp_get_wtime();

    // Calculate average
    double avg = (double)sum / n;

    // Display results
    cout << "\nMinimum value: " << min_val << endl;

    cout << "Maximum value: " << max_val << endl;

    cout << "Sum: " << sum << endl;

    cout << "Average: " << avg << endl;

    cout << "Execution time: "
         << (end - start)
         << " seconds" << endl;

    return 0;
}

/*
=================================================
EXPLANATION FOR VIVA
=================================================

1. What does this program do?
-------------------------------------------------
This program performs:
- Minimum element finding
- Maximum element finding
- Sum calculation
- Average calculation

using OpenMP parallel programming.

2. Why OpenMP is used?
-------------------------------------------------
OpenMP allows multiple threads
to process array elements simultaneously.

This improves execution speed
for large datasets.

3. What is reduction in OpenMP?
-------------------------------------------------
Reduction combines results from multiple threads
into a single final result safely.

Syntax:
#pragma omp parallel for reduction(operation:variable)

4. Reduction operations used
-------------------------------------------------
reduction(min:min_val)
-> Finds minimum value

reduction(max:max_val)
-> Finds maximum value

reduction(+:sum)
-> Adds partial sums from all threads

5. Why INT_MAX and INT_MIN are used?
-------------------------------------------------
INT_MAX:
Initial large value for minimum comparison

INT_MIN:
Initial small value for maximum comparison

6. Why long long is used for sum?
-------------------------------------------------
To avoid integer overflow
when array contains large numbers.

7. Time Complexity
-------------------------------------------------
Time Complexity = O(n)

Where:
n = number of elements

8. Advantages of Parallel Reduction
-------------------------------------------------
- Faster computation
- Efficient CPU utilization
- Thread-safe operations
- Easy parallel implementation

9. Applications
-------------------------------------------------
- Data analytics
- Statistical computations
- Scientific computing
- Big data processing

10. Sample Input
-------------------------------------------------
Enter number of elements: 5

Enter elements:
10 20 5 40 15

11. Sample Output
-------------------------------------------------
Minimum value: 5
Maximum value: 40
Sum: 90
Average: 18

*/