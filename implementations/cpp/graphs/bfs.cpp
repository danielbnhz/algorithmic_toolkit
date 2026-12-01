#include "bfs.h"

#include <iostream>
#include <vector>
#include <queue>
#include <stdexcept>
#include <string>
#include "../utilities/input_utils.h"

// --------------------------------------------------
// Resource limits
// --------------------------------------------------

constexpr int MAX_VERTICES = 625;
constexpr int MAX_EDGES = 10'000;


// --------------------------------------------------
// Queue display helper
// --------------------------------------------------

static std::string queue_to_string(std::queue<int> queue)
{
    std::string result = "[";

    while (!queue.empty())
    {
        result += std::to_string(queue.front());
        queue.pop();

        if (!queue.empty())
        {
            result += ", ";
        }
    }

    result += "]";
    return result;
}

// --------------------------------------------------
// BFS
// --------------------------------------------------

void run_bfs(std::istream& input, std::ostream& output)
{
    int vertex_count{};
    int edge_count{};

    if (!read_integer(
        input,
        output,
        "Number of vertices: ",
        vertex_count) ||
        vertex_count <= 0 ||
        vertex_count > MAX_VERTICES)
    {
        throw std::invalid_argument(
            "Vertex count must be between 1 and 625."
        );
    }
    if (!read_integer(
        input,
        output,
        "Number of edges: ",
        edge_count) ||
        edge_count < 0 ||
        edge_count > MAX_EDGES)
    {
        throw std::invalid_argument(
            "Edge count must be between 0 and 10000."
        );
    }

    // Build adjacency list.
    std::vector<std::vector<int>> graph(vertex_count);

    for (int i = 0; i < edge_count; ++i)
    {
        int from{};
        int to{};

        if (!read_integer(
            input,
            output,
            "Edge " + std::to_string(i + 1) + " - from: ",
            from))
        {
            throw std::invalid_argument(
                "Invalid edge input."
            );
        }

        if (!read_integer(
            input,
            output,
            "Edge " + std::to_string(i + 1) + " - to: ",
            to))
        {
            throw std::invalid_argument(
                "Invalid edge input."
            );
        }

        if (from < 0 || from >= vertex_count ||
            to < 0 || to >= vertex_count)
        {
            throw std::out_of_range(
                "Edge references a vertex outside the graph."
            );
        }

        graph[from].push_back(to);
        graph[to].push_back(from);
    }

    int start{};

    if (!read_integer(
        input,
        output,
        "Starting vertex: ",
        start))
    {
        throw std::invalid_argument(
            "Invalid starting vertex."
        );
    }

    if (start < 0 || start >= vertex_count)
    {
        throw std::out_of_range(
            "Starting vertex is outside the graph."
        );
    }
    // --------------------------------------------------
    // Display graph
    // --------------------------------------------------

    output << "\nAdjacency List:\n";

    for (int vertex = 0; vertex < vertex_count; ++vertex)
    {
        output << vertex << ": ";

        for (int neighbor : graph[vertex])
        {
            output << neighbor << " ";
        }

        output << "\n";
    }

    // --------------------------------------------------
    // Initialize BFS
    // --------------------------------------------------

    std::vector<bool> visited(vertex_count, false);
    std::vector<int> distance(vertex_count, -1);

    std::queue<int> frontier;
    std::vector<int> visit_order;

    visited[start] = true;
    distance[start] = 0;

    frontier.push(start);

    output << "\nStarting BFS from vertex " << start << "\n";
    output << "Initial queue: " << queue_to_string(frontier) << "\n";

    // --------------------------------------------------
    // BFS traversal
    // --------------------------------------------------

    while (!frontier.empty())
    {
        int current = frontier.front();
        frontier.pop();

        visit_order.push_back(current);

        output << "\n------------------------------------\n";
        output << "Dequeue: " << current << "\n";
        output << "Visit order: ";

        for (int vertex : visit_order)
        {
            output << vertex << " ";
        }

        output << "\n";

        // Examine adjacent vertices.
        for (int neighbor : graph[current])
        {
            if (!visited[neighbor])
            {
                // Mark visited when enqueued.
                visited[neighbor] = true;

                distance[neighbor] = distance[current] + 1;

                frontier.push(neighbor);

                output << "  Discover " << neighbor
                       << " (distance: " << distance[neighbor] << ")\n";

                output << "  Enqueue: " << neighbor << "\n";
            }
            else
            {
                output << "  Skip " << neighbor
                       << " (already visited or discovered)\n";
            }
        }

        output << "Queue: " << queue_to_string(frontier) << "\n";
    }

    // --------------------------------------------------
    // Results
    // --------------------------------------------------

    output << "\n====================================\n";
    output << "BFS COMPLETE\n";
    output << "====================================\n";

    output << "Visit order: ";

    for (int vertex : visit_order)
    {
        output << vertex << " ";
    }

    output << "\n\nDistances from vertex " << start << ":\n";

    for (int vertex = 0; vertex < vertex_count; ++vertex)
    {
        output << vertex << ": ";

        if (distance[vertex] == -1)
        {
            output << "Unreachable\n";
        }
        else
        {
            output << distance[vertex] << "\n";
        }
    }
}