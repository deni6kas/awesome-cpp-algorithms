# awesome-cpp-algorithms

A curated collection of classic C++ algorithms focused on graph processing, hashing, and competitive programming techniques

## Implementations

- `BFSAllPairs.cpp` — breadth-first search for computing distances in unweighted graphs.
- `Dijkstra.cpp` — Dijkstra's shortest path algorithm with a min-priority queue.
- `SPFA.cpp` — shortest path faster algorithm for graphs with negative weights.
- `LCA.cpp` — lowest common ancestor using binary lifting.
- `BitsetFloyd.cpp` — optimized transitive closure using bitsets.
- `Sieve.cpp` — prime generation with a sieve.
- `RollingHash.cpp` — polynomial rolling hash for substring comparison.
- `MaxFlow.cpp` — Edmonds-Karp maximum flow with explicit path extraction.

## Features

- Clean C++20 code.
- Minimal external dependencies.
- Good candidates for GitHub portfolio material.

## Build

```bash
cd awesome-cpp-algorithms
mkdir build
cd build
cmake ..
cmake --build .
```

## Run

From the build folder, invoke any of the executables:

```bash
./BFSAllPairs
./Dijkstra
./SPFA
./LCA
./BitsetFloyd
./Sieve
./RollingHash
./MaxFlow
```

## Notes

This repository is designed to demonstrate algorithmic problem solving and efficient C++ implementation techniques
