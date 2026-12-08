
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <charconv>
#include <system_error>
#include <exception>
#include "utilities/input_utils.h"
#include "graphs/bfs.h"
#include "graphs/dfs.h"
#include "search/kmp/kmp.h"
#include "graphs/dijkstra.h"

#include "linkedlist/reversal.h"
// --------------------------------------------------
// Algorithm module interface
// --------------------------------------------------
//
// Each algorithm implementation provides a function
// accepting an input stream and an output stream.
//
// This keeps the algorithms independent of main()
// and makes them easier to test later.
//
// Add new declarations as implementations are added.
//
void run_linked_list_reversal(std::istream& input, std::ostream& output);
void run_sliding_window(std::istream& input, std::ostream& output);
void run_binary_search(std::istream& input, std::ostream& output);
void run_quicksort(std::istream& input, std::ostream& output);
// --------------------------------------------------
// Algorithm registry
// --------------------------------------------------

struct Algorithm
{
    int id;
    std::string name;
    std::string description;

    void (*run)(std::istream&, std::ostream&);
};

const std::vector<Algorithm> algorithms =
{
    {
        1,
        "Sliding Window",
        "Maintains information about a moving contiguous range.",
        run_sliding_window
    },
    {
        2,
        "Binary Search",
        "Finds a target in a sorted array by repeatedly halving the search range.",
        run_binary_search
    },
    {
        3,
        "Quicksort",
        "Sorts an array through recursive pivot-based partitioning.",
        run_quicksort
    },
    {
        4,
        "Breadth-First Search",
        "Explores a graph level by level using a queue.",
        run_bfs
    },
{
    5,
    "Depth-First Search",
    "Explores a graph by following paths as deeply as possible before backtracking.",
    run_dfs
    },
{
    6,
    "Dijkstra's Algorithm",
    "Finds shortest paths through a weighted graph using nonnegative edge weights.",
    run_dijkstra
    },
{
    7,
    "Knuth-Morris-Pratt (KMP)",
    "Finds pattern occurrences in text using prefix-suffix information.",
    run_kmp
    },
{
    8,
    "Linked List Reversal",
    "Reverses a singly linked list by manipulating node pointers.",
    run_linked_list_reversal
    }
};


// --------------------------------------------------
// Menu
// --------------------------------------------------

void print_menu()
{
    std::cout << "\n";
    std::cout << "====================================\n";
    std::cout << "       ALGORITHMIC TOOLKIT\n";
    std::cout << "====================================\n";

    for (const auto& algorithm : algorithms)
    {
        std::cout << algorithm.id << ". "
                  << algorithm.name << "\n";

        std::cout << "   "
                  << algorithm.description << "\n";
    }

    std::cout << "\n0. Exit\n";
    std::cout << "====================================\n";
    std::cout << "Select an algorithm: ";
}

// --------------------------------------------------
// Algorithm selection
// --------------------------------------------------

const Algorithm* find_algorithm(int selection)
{
    for (const auto& algorithm : algorithms)
    {
        if (algorithm.id == selection)
        {
            return &algorithm;
        }
    }

    return nullptr;
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main()
{
    std::cout << "Welcome to the Algorithmic Toolkit!\n";

    while (true)
    {
        print_menu();

        int selection{};

        if (!read_integer(std::cin, selection))        {
            if (std::cin.eof())
            {
                std::cout << "\nInput closed. Exiting.\n";
                break;
            }

            std::cout << "\nInvalid input. Enter an integer.\n";
            continue;
        }

        if (selection == 0)
        {
            std::cout << "\nExiting Algorithmic Toolkit.\n";
            break;
        }

        const Algorithm* selected = find_algorithm(selection);

        if (selected == nullptr)
        {
            std::cout << "\nNo algorithm exists with that ID.\n";
            continue;
        }

        std::cout << "\n====================================\n";
        std::cout << "Running: " << selected->name << "\n";
        std::cout << "====================================\n\n";

        try
        {
            selected->run(std::cin, std::cout);
        }
        catch (const std::exception& error)
        {
            std::cout << "\nAlgorithm terminated with an error: "
                      << error.what() << "\n";
        }
        catch (...)
        {
            std::cout << "\nAlgorithm terminated with an unknown error.\n";
        }

        std::cout << "\n====================================\n";
        std::cout << "Algorithm execution complete.\n";
        std::cout << "====================================\n";
    }

    return 0;
}
