#include <iostream>
#include <cassert>
#include <vector>
#include <string>

#include "../Model/RubiksCube3dArray.cpp"
#include "../Model/RubiksCube1dArray.cpp"
#include "../Model/RubiksCubeBitboard.cpp"
#include "../Solver/DFSSolver.h"
#include "../Solver/BFSSolver.h"
#include "../Solver/IDDFSSolver.h"

using namespace std;

int tests_passed = 0;
int tests_failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        cout << "  [PASS] " << name << "\n";
        tests_passed++;
    } else {
        cout << "  [FAIL] " << name << "\n";
        tests_failed++;
    }
}

// ============== TEST GROUP 1: Initial State ==============
void test_initial_state() {
    cout << "\n=== Test Group 1: Initial State ===\n";
    RubiksCube3dArray c3d;
    RubiksCube1dArray c1d;
    RubiksCubeBitboard cbb;
    check(c3d.isSolved(), "3D Array starts solved");
    check(c1d.isSolved(), "1D Array starts solved");
    check(cbb.isSolved(), "Bitboard starts solved");
}

// ============== TEST GROUP 2: Single Moves ==============
void test_single_moves() {
    cout << "\n=== Test Group 2: Single Move Breaks Solved ===\n";
    RubiksCubeBitboard c1; c1.u(); check(!c1.isSolved(), "U breaks solved");
    RubiksCubeBitboard c2; c2.d(); check(!c2.isSolved(), "D breaks solved");
    RubiksCubeBitboard c3; c3.l(); check(!c3.isSolved(), "L breaks solved");
    RubiksCubeBitboard c4; c4.r(); check(!c4.isSolved(), "R breaks solved");
    RubiksCubeBitboard c5; c5.f(); check(!c5.isSolved(), "F breaks solved");
    RubiksCubeBitboard c6; c6.b(); check(!c6.isSolved(), "B breaks solved");
}

// ============== TEST GROUP 3: Move Inverses ==============
void test_move_inverses() {
    cout << "\n=== Test Group 3: Move Inverses ===\n";
    {RubiksCubeBitboard c; c.u(); c.uPrime(); check(c.isSolved(), "U -> U' = solved");}
    {RubiksCubeBitboard c; c.d(); c.dPrime(); check(c.isSolved(), "D -> D' = solved");}
    {RubiksCubeBitboard c; c.l(); c.lPrime(); check(c.isSolved(), "L -> L' = solved");}
    {RubiksCubeBitboard c; c.r(); c.rPrime(); check(c.isSolved(), "R -> R' = solved");}
    {RubiksCubeBitboard c; c.f(); c.fPrime(); check(c.isSolved(), "F -> F' = solved");}
    {RubiksCubeBitboard c; c.b(); c.bPrime(); check(c.isSolved(), "B -> B' = solved");}
}

// ============== TEST GROUP 4: Double Moves ==============
void test_double_moves() {
    cout << "\n=== Test Group 4: Double Moves ===\n";
    {RubiksCubeBitboard c; c.u2(); c.u2(); check(c.isSolved(), "U2 -> U2 = solved");}
    {RubiksCubeBitboard c; c.d2(); c.d2(); check(c.isSolved(), "D2 -> D2 = solved");}
    {RubiksCubeBitboard c; c.l2(); c.l2(); check(c.isSolved(), "L2 -> L2 = solved");}
    {RubiksCubeBitboard c; c.r2(); c.r2(); check(c.isSolved(), "R2 -> R2 = solved");}
    {RubiksCubeBitboard c; c.f2(); c.f2(); check(c.isSolved(), "F2 -> F2 = solved");}
    {RubiksCubeBitboard c; c.b2(); c.b2(); check(c.isSolved(), "B2 -> B2 = solved");}
}

// ============== TEST GROUP 5: Four Moves Cycle ==============
void test_four_moves_cycle() {
    cout << "\n=== Test Group 5: Four Identical Moves = Identity ===\n";
    {RubiksCubeBitboard c; c.u(); c.u(); c.u(); c.u(); check(c.isSolved(), "U x4 = solved");}
    {RubiksCubeBitboard c; c.d(); c.d(); c.d(); c.d(); check(c.isSolved(), "D x4 = solved");}
    {RubiksCubeBitboard c; c.l(); c.l(); c.l(); c.l(); check(c.isSolved(), "L x4 = solved");}
    {RubiksCubeBitboard c; c.r(); c.r(); c.r(); c.r(); check(c.isSolved(), "R x4 = solved");}
    {RubiksCubeBitboard c; c.f(); c.f(); c.f(); c.f(); check(c.isSolved(), "F x4 = solved");}
    {RubiksCubeBitboard c; c.b(); c.b(); c.b(); c.b(); check(c.isSolved(), "B x4 = solved");}
}

// ============== TEST GROUP 6: Representation Parity ==============
void test_representation_parity() {
    cout << "\n=== Test Group 6: Representation Parity ===\n";
    RubiksCube3dArray c3d;
    RubiksCube1dArray c1d;
    RubiksCubeBitboard cbb;

    c3d.u(); c3d.r(); c3d.f();
    c1d.u(); c1d.r(); c1d.f();
    cbb.u(); cbb.r(); cbb.f();

    bool match = true;
    for (int face = 0; face < 6; face++) {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                auto f = static_cast<RubiksCube::FACE>(face);
                if (c3d.getColor(f, row, col) != c1d.getColor(f, row, col) ||
                    c3d.getColor(f, row, col) != cbb.getColor(f, row, col)) {
                    match = false;
                }
            }
        }
    }
    check(match, "3D, 1D, and Bitboard produce same state after U R F");
}

// ============== TEST GROUP 7: Random Shuffle + Inverse ==============
void test_random_shuffle_inverse() {
    cout << "\n=== Test Group 7: Random Shuffle + Inverse ===\n";
    RubiksCubeBitboard cube;
    auto moves = cube.randomShuffleCube(10);
    for (int i = (int)moves.size() - 1; i >= 0; i--) {
        cube.invert(moves[i]);
    }
    check(cube.isSolved(), "10-move shuffle + reverse inversion = solved");
}

// ============== TEST GROUP 8: DFS Solver ==============
void test_dfs_solver() {
    cout << "\n=== Test Group 8: DFS Solver ===\n";
    RubiksCubeBitboard cube;
    cube.randomShuffleCube(3);
    DFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 8);
    auto solution = solver.solve();
    check(solver.rubiksCube.isSolved(), "DFS solves 3-move shuffle");
    check(solution.size() > 0, "DFS returns non-empty solution");
}

// ============== TEST GROUP 9: BFS Solver ==============
void test_bfs_solver() {
    cout << "\n=== Test Group 9: BFS Solver ===\n";
    RubiksCubeBitboard cube;
    cube.randomShuffleCube(3);
    BFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube);
    auto solution = solver.solve();
    check(solver.rubiksCube.isSolved(), "BFS solves 3-move shuffle");
    check(solution.size() <= 3, "BFS finds optimal solution (<= 3 moves)");
}

// ============== TEST GROUP 10: IDDFS Solver ==============
void test_iddfs_solver() {
    cout << "\n=== Test Group 10: IDDFS Solver ===\n";
    RubiksCubeBitboard cube;
    cube.randomShuffleCube(3);
    IDDFSSolver<RubiksCubeBitboard, HashBitboard> solver(cube, 7);
    auto solution = solver.solve();
    check(solver.rubiksCube.isSolved(), "IDDFS solves 3-move shuffle");
    check(solution.size() > 0, "IDDFS returns non-empty solution");
}

int main() {
    cout << "==========================================\n";
    cout << "   RUBIK'S CUBE SOLVER - TEST SUITE\n";
    cout << "==========================================\n";

    test_initial_state();
    test_single_moves();
    test_move_inverses();
    test_double_moves();
    test_four_moves_cycle();
    test_representation_parity();
    test_random_shuffle_inverse();
    test_dfs_solver();
    test_bfs_solver();
    test_iddfs_solver();

    cout << "\n==========================================\n";
    cout << "   RESULTS: " << tests_passed << " passed, " << tests_failed << " failed\n";
    cout << "==========================================\n";

    return tests_failed > 0 ? 1 : 0;
}
