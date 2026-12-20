# Graph Properties Analyzer (C++)

A console program that reads several simple undirected graphs from standard input and computes their properties. Made in 2024 for the Algorithms and Data Structures course at Gdańsk University of Technology.

**No STL containers are used for the algorithms.** The vector, singly linked list, stack (array-based and list-based) and queue are my own implementations, and so are quicksort and merge sort.

## What it computes

For every graph:

| # | Property | Method |
|---|---|---|
| 1 | Degree sequence (non-increasing) | Vertex degrees sorted with my own sort |
| 2 | Number of connected components | Graph traversal with my own stack |
| 3 | Bipartiteness | Two-colouring during traversal |
| 4 | Eccentricity of every vertex | BFS from every vertex with my own queue (a Floyd–Warshall version is also included for comparison) |
| 5 | Planarity | Not implemented (prints `?`) |
| 6 | Vertex colouring | Greedy colouring and the LF method (largest degree first); a third colouring method is not implemented (prints `?`) |
| 7 | Number of different C4 subgraphs | Bounded-depth search with stacks |
| 8 | Number of edges in the graph complement | `n(n-1)/2 - |E|` |

## Input format

```
k                    number of graphs
n                    order of graph 1
d v1 v2 ... vd       for each of the n vertices: its degree, then the numbers of its neighbours
...
```

## Build

The project is a Visual Studio solution (`aids_proj_3.sln`). Open it in Visual Studio and build. In Debug builds it uses the MSVC CRT debug heap (`crtdbg.h`) to report memory leaks, so building it with GCC or Clang needs those lines removed first.

## Files

| File | Contents |
|---|---|
| `aids_proj_3.cpp` | Input, running the tasks, freeing memory |
| `graph.h/.cpp` | Graph class and all algorithms |
| `vector`, `linkedlist`, `stack`, `stack_vector`, `stack_list`, `queue` | My own data structures |
| `my_algorithm.h/.cpp` | Quicksort, merge sort, helper functions |
