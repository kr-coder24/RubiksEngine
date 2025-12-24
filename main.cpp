#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <cstdlib>

#include "Model/RubiksCube3dArray.cpp"
#include "Model/RubiksCube1dArray.cpp"
#include "Model/RubiksCubeBitboard.cpp"
#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDAstarSolver.h"
#include "PatternDatabases/CornerDBMaker.h"

#ifndef NO_OPENCV
#include "Scanner/CubeScanner.h"
#endif

using namespace std;

void printMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "     RUBIK'S CUBE SOLVER ENGINE\n";
    cout << "========================================\n";
    cout << " 1. Test Cube Operations\n";
    cout << " 2. Solve with DFS\n";
    cout << " 3. Solve with BFS\n";
    cout << " 4. Solve with IDDFS\n";
    cout << " 5. Solve with IDA* (Pattern Database)\n";
    cout << " 6. Build Corner Pattern Database\n";
    cout << " 7. Benchmark Solvers (DFS vs BFS vs IDDFS)\n";
#ifndef NO_OPENCV
    cout << " 8. Scan Cube via Webcam\n";
#endif
    cout << " 0. Exit\n";
    cout << "========================================\n";
    cout << " Enter choice: ";
}

void printSolutionSteps(RubiksCubeBitboard& cube, const vector<RubiksCube::MOVE>& moves) {
    cout << "\n--- Step-by-step visualization ---\n";
    RubiksCubeBitboard temp = cube;
    for (int i = 0; i < (int)moves.size(); i++) {
        cout << "\nStep " << (i + 1) << ": Apply " << RubiksCube::getMove(moves[i]) << "\n";
        temp.move(moves[i]);
        temp.print();
    }
    if (temp.isSolved()) {
        cout << "\nCube is SOLVED!\n";
    }
}

void testCubeOperations() {
    cout << "\n--- Testing Cube Operations ---\n";

    RubiksCube3dArray cube3d;
    RubiksCube1dArray cube1d;
    RubiksCubeBitboard cubeBB;

    cout << "Initial state (Bitboard representation):\n";
    cubeBB.print();

    cout << "All representations solved? "
         << (cube3d.isSolved() ? "3D:YES " : "3D:NO ")
         << (cube1d.isSolved() ? "1D:YES " : "1D:NO ")
         << (cubeBB.isSolved() ? "BB:YES " : "BB:NO ")
         << "\n";

    cout << "\nShuffling with 5 random moves...\n";
    auto moves = cubeBB.randomShuffleCube(5);
    cout << "Shuffle moves: ";
    for (auto m : moves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";

    cubeBB.print();
    cout << "Solved after shuffle? " << (cubeBB.isSolved() ? "YES" : "NO") << "\n";

    cout << "\nApplying inverse moves to restore...\n";
    for (int i = (int)moves.size() - 1; i >= 0; i--) {
        cubeBB.invert(moves[i]);
    }
    cout << "Solved after inversion? " << (cubeBB.isSolved() ? "YES" : "NO") << "\n";
}

void solveDFS() {
    cout << "\nEnter number of random shuffles (recommended 1-6): ";
    int n; cin >> n;

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(n);
    cout << "\nShuffle (" << n << " moves): ";
    for (auto m : shuffleMoves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    cube.print();

    cout << "\nSolving with DFS (max depth 8)...\n";
    auto start = chrono::high_resolution_clock::now();
    DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 8);
    auto solution = solver.solve();
    auto end = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
    cout << "Solution (" << solution.size() << " moves): ";
    for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    solver.rubiksCube.print();

    cout << "\nShow step-by-step? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') printSolutionSteps(cube, solution);
}

void solveBFS() {
    cout << "\nEnter number of random shuffles (recommended 1-6): ";
    int n; cin >> n;

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(n);
    cout << "\nShuffle (" << n << " moves): ";
    for (auto m : shuffleMoves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    cube.print();

    cout << "\nSolving with BFS...\n";
    auto start = chrono::high_resolution_clock::now();
    BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
    auto solution = solver.solve();
    auto end = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
    cout << "Solution (" << solution.size() << " moves): ";
    for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    solver.rubiksCube.print();

    cout << "\nShow step-by-step? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') printSolutionSteps(cube, solution);
}

void solveIDDFS() {
    cout << "\nEnter number of random shuffles (recommended 1-7): ";
    int n; cin >> n;

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(n);
    cout << "\nShuffle (" << n << " moves): ";
    for (auto m : shuffleMoves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    cube.print();

    cout << "\nSolving with IDDFS (max depth 7)...\n";
    auto start = chrono::high_resolution_clock::now();
    IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 7);
    auto solution = solver.solve();
    auto end = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
    cout << "Solution (" << solution.size() << " moves): ";
    for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    solver.rubiksCube.print();

    cout << "\nShow step-by-step? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') printSolutionSteps(cube, solution);
}

void solveIDAStar() {
    cout << "\nEnter pattern database file path (e.g. Databases/cornerDepth5V1.txt): ";
    string fileName; cin >> fileName;

    cout << "Enter number of random shuffles (recommended 1-13): ";
    int n; cin >> n;

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(n);
    cout << "\nShuffle (" << n << " moves): ";
    for (auto m : shuffleMoves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    cube.print();

    cout << "\nSolving with IDA* (loading pattern database)...\n";
    auto start = chrono::high_resolution_clock::now();
    IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, fileName);
    auto solution = solver.solve();
    auto end = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
    cout << "Solution (" << solution.size() << " moves): ";
    for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";
    solver.rubiksCube.print();

    cout << "\nShow step-by-step? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') printSolutionSteps(cube, solution);
}

void buildPatternDatabase() {
    cout << "\nEnter output file path (e.g. Databases/cornerDepth5V1.txt): ";
    string fileName; cin >> fileName;

    cout << "Building corner pattern database (this may take a few minutes)...\n";
    auto start = chrono::high_resolution_clock::now();
    CornerDBMaker dbMaker(fileName, 0x99);
    dbMaker.bfsAndStore();
    auto end = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double, milli>(end - start).count();

    cout << "Database built and saved to: " << fileName << "\n";
    cout << "Time taken: " << fixed << setprecision(2) << elapsed / 1000.0 << " seconds\n";
}

void benchmark() {
    cout << "\nEnter number of random shuffles for benchmark (recommended 2-5): ";
    int n; cin >> n;

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(n);
    cout << "\nShuffle (" << n << " moves): ";
    for (auto m : shuffleMoves) cout << RubiksCube::getMove(m) << " ";
    cout << "\n";

    // DFS
    {
        RubiksCubeBitboard cubeCopy = cube;
        cout << "\n--- DFS Solver (max depth 7) ---\n";
        auto start = chrono::high_resolution_clock::now();
        DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cubeCopy, 7);
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();
        double elapsed = chrono::duration<double, milli>(end - start).count();
        cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
        cout << "Solution (" << solution.size() << " moves): ";
        for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
        cout << "\n";
    }

    // BFS
    {
        RubiksCubeBitboard cubeCopy = cube;
        cout << "\n--- BFS Solver ---\n";
        auto start = chrono::high_resolution_clock::now();
        BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cubeCopy);
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();
        double elapsed = chrono::duration<double, milli>(end - start).count();
        cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
        cout << "Solution (" << solution.size() << " moves): ";
        for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
        cout << "\n";
    }

    // IDDFS
    {
        RubiksCubeBitboard cubeCopy = cube;
        cout << "\n--- IDDFS Solver (max depth 7) ---\n";
        auto start = chrono::high_resolution_clock::now();
        IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cubeCopy, 7);
        auto solution = solver.solve();
        auto end = chrono::high_resolution_clock::now();
        double elapsed = chrono::duration<double, milli>(end - start).count();
        cout << "Moves: " << solution.size() << " | Time: " << fixed << setprecision(2) << elapsed << " ms\n";
        cout << "Solution (" << solution.size() << " moves): ";
        for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
        cout << "\n";
    }

    cout << "\n(BFS always finds the shortest path. DFS/IDDFS may find longer solutions.)\n";
}

int main() {
    srand(time(0));

    int choice;
    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: testCubeOperations(); break;
            case 2: solveDFS(); break;
            case 3: solveBFS(); break;
            case 4: solveIDDFS(); break;
            case 5: solveIDAStar(); break;
            case 6: buildPatternDatabase(); break;
            case 7: benchmark(); break;
#ifndef NO_OPENCV
            case 8: {
                string fileName;
                cout << "\nEnter pattern database file path: ";
                cin >> fileName;
                CubeScanner scanner(0);
                RubiksCubeBitboard cube;
                scanner.scan(cube);
                cube.print();
                IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, fileName);
                auto solution = solver.solve();
                cout << "Solution: ";
                for (auto m : solution) cout << RubiksCube::getMove(m) << " ";
                cout << "\n";
                solver.rubiksCube.print();
                break;
            }
#endif
            case 0:
                cout << "Exiting. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}