#include <iostream>
#include <vector>
#include <omp.h>   // OpenMP library for parallel programming

using namespace std;

int main() {

    int n;

    // Input number of vertices in graph
    cout << "Enter number of vertices: ";
    cin >> n;

    // Create adjacency matrix of size n x n
    vector<vector<int>> graph(n, vector<int>(n));

    // Input adjacency matrix
    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    int start;

    // Input starting vertex for BFS traversal
    cout << "Enter starting vertex: ";
    cin >> start;

    // Array to keep track of visited vertices
    vector<bool> visited(n, false);

    // current_level stores nodes of current BFS level
    // next_level stores nodes of next BFS level
    vector<int> current_level, next_level;

    // Mark starting node as visited
    visited[start] = true;

    // Push starting node into current level
    current_level.push_back(start);

    cout << "BFS Traversal: ";

    // Continue until all levels are processed
    while (!current_level.empty()) {

        // Clear next level before filling it
        next_level.clear();

        // Print all nodes of current level
        for (int node : current_level) {
            cout << node << " ";
        }

        // Parallel loop for processing all nodes
        // in current BFS level simultaneously
        #pragma omp parallel for
        for (int i = 0; i < (int)current_level.size(); i++) {

            int u = current_level[i];

            // Traverse all adjacent vertices
            for (int v = 0; v < n; v++) {

                // If edge exists between u and v
                if (graph[u][v] == 1) {

                    bool should_add = false;

                    // Critical section prevents race condition
                    // while checking/updating visited array
                    #pragma omp critical
                    {
                        if (!visited[v]) {
                            visited[v] = true;
                            should_add = true;
                        }
                    }

                    // Add vertex to next level safely
                    if (should_add) {

                        // Critical section for push_back
                        // because vector is shared resource
                        #pragma omp critical
                        {
                            next_level.push_back(v);
                        }
                    }
                }
            }
        }

        // Move to next BFS level
        current_level = next_level;
    }

    cout << endl;

    return 0;
}

/*
===========================
EXPLANATION FOR VIVA
===========================

1. What is BFS?
--------------------------------
BFS (Breadth First Search) is a graph traversal algorithm
that visits vertices level by level.

Example:
First visit source node,
then all its neighbors,
then neighbors of neighbors.

2. What is used here?
--------------------------------
- Adjacency Matrix representation of graph
- OpenMP for parallel processing

3. Why OpenMP?
--------------------------------
OpenMP is used to parallelize BFS traversal.

Nodes in the same BFS level can be processed simultaneously,
which improves performance for large graphs.

4. What is current_level?
--------------------------------
current_level stores all vertices present at the current BFS depth.

5. What is next_level?
--------------------------------
next_level stores vertices to be processed in next iteration.

6. Why critical section is used?
--------------------------------
Multiple threads may try to:
- update visited array
- push elements into next_level vector

This can cause race condition.

#pragma omp critical ensures only one thread
accesses shared resource at a time.

7. Time Complexity
--------------------------------
For adjacency matrix representation:
Time Complexity = O(V^2)

Where:
V = number of vertices

8. Applications of BFS
--------------------------------
- Shortest path in unweighted graph
- Social networking
- Web crawling
- Network broadcasting
- GPS navigation systems

9. Sample Input
--------------------------------
Enter number of vertices: 4

Enter adjacency matrix:
0 1 1 0
1 0 1 1
1 1 0 0
0 1 0 0

Enter starting vertex: 0

10. Sample Output
--------------------------------
BFS Traversal: 0 1 2 3

*/