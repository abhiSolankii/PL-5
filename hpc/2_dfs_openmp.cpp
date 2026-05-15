#include <iostream>
#include <vector>
#include <stack>
#include <omp.h>   // OpenMP library

using namespace std;

int main() {

    int n;

    // Input number of vertices
    cout << "Enter number of vertices: ";
    cin >> n;

    // Create adjacency matrix
    vector<vector<int>> graph(n, vector<int>(n));

    // Input adjacency matrix
    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    int start;

    // Input starting vertex
    cout << "Enter starting vertex: ";
    cin >> start;

    // Visited array to track visited nodes
    vector<bool> visited(n, false);

    // Stack used for DFS traversal
    stack<int> st;

    // Push starting vertex into stack
    st.push(start);

    cout << "DFS Traversal: ";

    // Continue until stack becomes empty
    while (!st.empty()) {

        int node;

        // Critical section used for safe stack access
        // Only one thread can pop at a time
        #pragma omp critical
        {
            node = st.top();
            st.pop();
        }

        // Process node only if not visited
        if (!visited[node]) {

            // Mark node as visited
            visited[node] = true;

            // Print current node
            cout << node << " ";

            // Traverse adjacent vertices
            // Reverse order is used to maintain proper DFS order
            for (int i = n - 1; i >= 0; i--) {

                // If edge exists and node not visited
                if (graph[node][i] == 1 && !visited[i]) {

                    // Push adjacent node into stack
                    st.push(i);
                }
            }
        }
    }

    cout << endl;

    return 0;
}

/*
===========================
EXPLANATION FOR VIVA
===========================

1. What is DFS?
--------------------------------
DFS (Depth First Search) is a graph traversal algorithm
that explores one path completely before backtracking.

It uses stack data structure.

2. What data structure is used?
--------------------------------
- Adjacency Matrix for graph representation
- Stack for DFS traversal

3. Why stack is used?
--------------------------------
DFS follows LIFO (Last In First Out) principle.

The most recently discovered node
is explored first.

4. Why reverse loop is used?
--------------------------------
Loop runs from n-1 to 0 so that
smaller indexed vertices are processed first
when popped from stack.

This maintains standard DFS traversal order.

5. Why OpenMP critical section is used?
--------------------------------
Stack is a shared resource.

Multiple threads accessing stack simultaneously
can cause race condition.

#pragma omp critical ensures safe pop operation.

6. Is DFS fully parallel here?
--------------------------------
No.

Only stack access is protected using OpenMP.
DFS traversal itself remains sequential
to preserve correct DFS order.

7. Time Complexity
--------------------------------
For adjacency matrix representation:
Time Complexity = O(V^2)

Where:
V = number of vertices

8. Applications of DFS
--------------------------------
- Cycle detection
- Topological sorting
- Path finding
- Maze solving
- Connected components

9. Sample Input
--------------------------------
Enter number of vertices: 4

Enter adjacency matrix:
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0

Enter starting vertex: 0

10. Sample Output
--------------------------------
DFS Traversal: 0 1 3 2

*/