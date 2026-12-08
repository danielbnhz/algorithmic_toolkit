cmake_minimum_required(VERSION 3.30)
project(algorithmic_toolkit)

set(CMAKE_CXX_STANDARD 20)

add_executable(algorithmic_toolkit
        implementations/cpp/main.cpp
        implementations/cpp/sliding-window/sliding_window.cpp
        implementations/cpp/search/binary_search.cpp
        implementations/cpp/sorting/quicksort.cpp
        implementations/cpp/utilities/input_utils.cpp
        implementations/cpp/utilities/input_utils.h
        implementations/cpp/graphs/bfs.cpp
        implementations/cpp/graphs/bfs.h
        implementations/cpp/graphs/dfs.cpp
        implementations/cpp/graphs/dfs.h
        implementations/cpp/graphs/dijkstra.cpp
        implementations/cpp/graphs/dijkstra.h
        implementations/cpp/search/kmp/kmp.cpp
        implementations/cpp/search/kmp/kmp.h
        implementations/cpp/linkedlist/reversal.cpp
        implementations/cpp/linkedlist/reversal.h
)
