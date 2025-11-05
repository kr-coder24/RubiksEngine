cmake_minimum_required(VERSION 3.14)
project(rubiks_cube_solver)

set(CMAKE_CXX_STANDARD 14)

# ─── Model Layer ───
set(MODEL_SOURCES
    Model/RubiksCube.cpp
    Model/RubiksCube.h
)

# Note: RubiksCube3dArray.cpp, RubiksCube1dArray.cpp, RubiksCubeBitboard.cpp
# are included as headers by main.cpp (they contain inline class definitions).
# They should NOT be listed as compiled sources to avoid duplicate symbols.

# ─── Pattern Database Layer ───
set(PATTERNDB_SOURCES
    PatternDatabases/math.h
    PatternDatabases/math.cpp
    PatternDatabases/NibbleArray.h
    PatternDatabases/NibbleArray.cpp
    PatternDatabases/PatternDatabase.h
    PatternDatabases/PatternDatabase.cpp
    PatternDatabases/PermutationIndexer.h
    PatternDatabases/CornerPatternDatabase.h
    PatternDatabases/CornerPatternDatabase.cpp
    PatternDatabases/CornerDBMaker.h
    PatternDatabases/CornerDBMaker.cpp
)

# ─── Solver Layer (header-only) ───
set(SOLVER_HEADERS
    Solver/DFSSolver.h
    Solver/BFSSolver.h
    Solver/IDDFSSolver.h
    Solver/IDAstarSolver.h
)

# ─── Include Directories ───
include_directories(${CMAKE_SOURCE_DIR})
include_directories(Model)

# ─── Main Executable ───
add_executable(rubiks_cube_solver
    main.cpp
    ${MODEL_SOURCES}
    ${PATTERNDB_SOURCES}
    ${SOLVER_HEADERS}
)

# ─── OpenCV (optional) ───
find_package(OpenCV QUIET)
if(OpenCV_FOUND)
    include_directories(${OpenCV_INCLUDE_DIRS})
    target_sources(rubiks_cube_solver PRIVATE
        Scanner/CubeScanner.h
        Scanner/CubeScanner.cpp
    )
    target_link_libraries(rubiks_cube_solver ${OpenCV_LIBS})
else()
    target_compile_definitions(rubiks_cube_solver PRIVATE NO_OPENCV)
    message(STATUS "OpenCV not found - building without webcam scanner")
endif()

# ─── Test Executable ───
add_executable(rubiks_cube_tests
    Tests/test_runner.cpp
    ${MODEL_SOURCES}
)
