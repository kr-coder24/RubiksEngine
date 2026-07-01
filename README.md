# Rubik's Cube Solver Engine

A high-performance C++ Rubik's Cube solver featuring multiple solving algorithms, three different cube representations, and an interactive command-line interface.

## Features

- **3 Cube Representations**: 3D Array, 1D Array, and Bitboard (for extreme memory efficiency)
- **4 Solving Algorithms**:
  - **DFS** (Depth-First Search)
  - **BFS** (Breadth-First Search) — guarantees shortest solution
  - **IDDFS** (Iterative Deepening DFS) — optimal memory + shortest path
  - **IDA*** (Iterative Deepening A*) — uses corner pattern database heuristic
- **Corner Pattern Database**: Pre-computed heuristic with 88M+ states for IDA*
- **Performance Benchmarking**: Compare solving speed across algorithms
- **Step-by-Step Visualization**: Watch each move applied to the cube
- **OpenCV Webcam Scanner** (optional): Scan a physical cube via webcam

## Project Structure

```
├── Model/                      # Cube representations
│   ├── RubiksCube.h/.cpp       # Abstract base class
│   ├── RubiksCube3dArray.cpp   # 3D array representation
│   ├── RubiksCube1dArray.cpp   # Flat 1D array representation
│   └── RubiksCubeBitboard.cpp  # Bitboard representation (most efficient)
├── Solver/                     # Search algorithms (header-only)
│   ├── DFSSolver.h
│   ├── BFSSolver.h
│   ├── IDDFSSolver.h
│   └── IDAstarSolver.h
├── PatternDatabases/           # IDA* heuristic infrastructure
│   ├── CornerPatternDatabase   # Corner-piece pattern database
│   ├── CornerDBMaker           # BFS-based database builder
│   ├── PermutationIndexer.h    # Lehmer code permutation ranking
│   ├── NibbleArray             # 4-bit packed storage
│   └── math                    # Combinatorial utilities
├── Scanner/                    # OpenCV webcam scanner (optional)
├── Tests/                      # Automated test suite
│   └── test_runner.cpp
├── Databases/                  # Pre-generated pattern databases
├── main.cpp                    # Interactive CLI
└── CMakeLists.txt              # Build configuration
```

## Build & Run

### Method 1: CMake (recommended if you have CMake installed)

```bash
mkdir build && cd build
cmake ..
cmake --build .

# Run solver
./rubiks_cube_solver

# Run tests
./rubiks_cube_tests
```

### Method 2: Direct g++ Compile (no CMake required)

**Compile and run the test suite:**
```bash
g++ -std=c++14 Tests/test_runner.cpp Model/RubiksCube.cpp -o tests.exe
./tests.exe
```

**Compile and run the main solver (without OpenCV):**
```bash
g++ -std=c++14 -DNO_OPENCV main.cpp Model/RubiksCube.cpp PatternDatabases/math.cpp PatternDatabases/NibbleArray.cpp PatternDatabases/PatternDatabase.cpp PatternDatabases/CornerPatternDatabase.cpp PatternDatabases/CornerDBMaker.cpp -o solver.exe
./solver.exe
```

## Usage

When you run the solver, you'll see an interactive menu:

```
========================================
     RUBIK'S CUBE SOLVER ENGINE
========================================
 1. Test Cube Operations
 2. Solve with DFS
 3. Solve with BFS
 4. Solve with IDDFS
 5. Solve with IDA* (Pattern Database)
 6. Build Corner Pattern Database
 7. Benchmark Solvers (DFS vs BFS vs IDDFS)
 0. Exit
========================================
```

### Quick Start
1. Try **Option 7 (Benchmark)** first — it compares DFS, BFS, and IDDFS on the same scramble
2. To use IDA*, first build the pattern database with **Option 6**, then use **Option 5**

## Algorithm Comparison

| Algorithm | Optimal? | Memory | Best For |
|-----------|----------|--------|----------|
| DFS | No | O(d) | Quick (non-optimal) solutions |
| BFS | Yes | O(b^d) | Short scrambles (≤6 moves) |
| IDDFS | Yes | O(d) | Medium scrambles (≤7 moves) |
| IDA* | Yes | O(d) | Deep scrambles (≤15 moves) |

## Memory Constraints & Benchmarking

When using the **BFS** solver, the program keeps all explored cube states in memory. Due to the high branching factor (18 possible moves per state), a scramble of just 5 or 6 moves can generate over a million states. On compilers with standard memory limits, this can easily exceed available RAM and cause a `std::bad_alloc` crash. 

This limitation is precisely why **IDDFS** and **IDA\*** are implemented in this engine. They provide the exact same shortest-path guarantees as BFS, but operate with the $O(d)$ memory efficiency of DFS. This completely eliminates memory allocation crashes, allowing the engine to solve much deeper scrambles.

## Technologies

- **Language**: C++14
- **Build System**: CMake 3.14+ (optional)
- **Optional**: OpenCV for webcam scanning