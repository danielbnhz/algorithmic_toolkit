
#include "dfs.h"
#include "../utilities/input_utils.h"

#include <iostream>
#include <vector>

// --------------------------------------------------
// DFS traversal
// --------------------------------------------------

void dfs_visit(
    int current,
    const std::vector<std::vector<int>>& graph,
    std::vector<bool>& visited,
    std::vector<int>& visit_order)
{
    // Mark the current vertex as visited.
    visited[current] = true;

    // Record the visitation order.
    visit_order.push_back(current);

    // Explore every neighboring vertex.
    for (int neighbor : graph[current])
    {
        // Only explore vertices we haven't visited.
        if (!visited[neighbor])
        {
            dfs_visit(
                neighbor,
                graph,
                visited,
                visit_order
            );
        }
    }
}

// --------------------------------------------------
// Algorithm interface
// --------------------------------------------------

void run_dfs(
    std::istream& input,
    std::ostream& output)
{
    constexpr int MAX_VERTICES = 625;
    constexpr int MAX_EDGES = 10000;

    int vertex_count{};
    int edge_count{};
    int start{};

    // Read vertex count.
    if (!read_integer(
        input,
        output,
        "Number of vertices: ",
        vertex_count))
    {
        output << "\nInvalid vertex count.\n";
        return;
    }

    if (vertex_count < 1 ||
        vertex_count > MAX_VERTICES)
    {
        output << "\nVertex count must be between 1 and "
               << MAX_VERTICES << ".\n";
        return;
    }

    // Read edge count.
    if (!read_integer(
        input,
        output,
        "Number of edges: ",
        edge_count))
    {
        output << "\nInvalid edge count.\n";
        return;
    }

    if (edge_count < 0 ||
        edge_count > MAX_EDGES)
    {
        output << "\nEdge count must be between 0 and "
               << MAX_EDGES << ".\n";
        return;
    }

    // Build adjacency list.
    std::vector<std::vector<int>> graph(vertex_count);

    output << "\nEnter each edge as: from to\n";

    for (int i = 0; i < edge_count; ++i)
    {
        int from{};
        int to{};

        output << "Edge " << i + 1 << " - from: ";

        if (!read_integer(input, from))
        {
            output << "\nInvalid edge input.\n";
            return;
        }

        output << "Edge " << i + 1 << " - to: ";

        if (!read_integer(input, to))
        {
            output << "\nInvalid edge input.\n";
            return;
        }

        if (from < 0 || from >= vertex_count ||
            to < 0 || to >= vertex_count)
        {
            output << "\nInvalid vertex index. "
                   << "Valid indices are 0 through "
                   << vertex_count - 1 << ".\n";
            return;
        }

        // Undirected graph: add both directions.
        graph[from].push_back(to);
        graph[to].push_back(from);
    }

    // Read starting vertex.
    if (!read_integer(
        input,
        output,
        "\nStarting vertex: ",
        start))
    {
        output << "\nInvalid starting vertex.\n";
        return;
    }

    if (start < 0 || start >= vertex_count)
    {
        output << "\nStarting vertex is out of range.\n";
        return;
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
    // Execute DFS
    // --------------------------------------------------

    std::vector<bool> visited(vertex_count, false);
    std::vector<int> visit_order;

    dfs_visit(
        start,
        graph,
        visited,
        visit_order
    );

    // --------------------------------------------------
    // Display results
    // --------------------------------------------------

    output << "\nDFS Visit Order:\n";

    for (int vertex : visit_order)
    {
        output << vertex << " ";
    }

    output << "\n";

    output << "\nVisited " << visit_order.size()
           << " of " << vertex_count
           << " vertices.\n";

    if (visit_order.size() < static_cast<std::size_t>(vertex_count))
    {
        output << "Some vertices are disconnected "
               << "from the starting vertex.\n";
    }
}
