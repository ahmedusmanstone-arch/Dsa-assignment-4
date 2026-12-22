# DSA Assignment 4 — Information & Navigation System
**Student:** Usman Ahmed | **Roll No.:** F24-1895  
**University:** University of Haripur, Department of IT | **Language:** C++11

## Personalized values
RR=95, T=9, U=5. Hash size=11+(95 mod 5)=11.  
Hash function: (ASCII sum of all characters + 95) mod 11.  
BST keys in insertion order: 95, 8, 21, 34, 47, 60, 73, 86, 99, 12.  
Graph start=95 mod 7=4; Dijkstra destination=(95+3) mod 7=0.

## Implementation
- Separate chaining and linear probing hash tables.
- BST insertion, search, traversals, min/max, edge-height and root deletion.
- Weighted undirected adjacency-list graph, BFS, DFS and connectivity.
- Dijkstra using a custom binary min-heap.
- Kahn topological sorting using an array queue and cycle detection.

## Compile
```bash
g++ -std=c++11 -Wall -Wextra -pedantic Source_Code/Assignment4.cpp -o Assignment4
./Assignment4
```
Enter seven real locations and 10–21 unique bidirectional roads with positive whole-kilometre distances. Verify road distances in Google Maps using one travel mode. Include three original map screenshots and a hand-drawn BST diagram. Complete actual results and reflection before submission.
