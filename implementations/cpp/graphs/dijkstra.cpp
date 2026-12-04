
#include "dijkstra.h"

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <functional>
#include <algorithm>
#include <utility>

#include "../utilities/input_utils.h"

// --------------------------------------------------
// Graph representation
// --------------------------------------------------

struct WeightedEdge
{
    int destination;
    int weight;
};

// --------------------------------------------------
// Dijkstra's Algorithm
// --------------------------------------------------

void run_dijkstra(std::istream& input, std::ostream& output)
{
    int vertex_count{};
    int edge_count{};

    output << "Number of vertices: ";

    if (!read_integer(input, vertex_count) || vertex_count <= 0)
    {
        output << "Invalid number of vertices.\n";
        return;
    }

    output << "Number of edges: ";

    if (!read_integer(input, edge_count) || edge_count < 0)
    {
        output << "Invalid number of edges.\n";
        return;
    }

    // Build an undirected weighted graph.
    std::vector<std::vector<WeightedEdge>> graph(vertex_count);

    output << "\nEnter each edge's vertices and weight.\n";

    for (int i = 0; i < edge_count; ++i)
    {
        int from{};
        int to{};
        int weight{};

        output << "\nEdge " << i + 1 << " - from: ";

        if (!read_integer(input, from))
        {
            output << "Invalid input.\n";
            return;
        }

        output << "Edge " << i + 1 << " - to: ";

        if (!read_integer(input, to))
        {
            output << "Invalid input.\n";
            return;
        }

        output << "Edge " << i + 1 << " - weight: ";

        if (!read_integer(input, weight))
        {
            output << "Invalid input.\n";
            return;
        }

        if (from < 0 || from >= vertex_count ||
            to < 0 || to >= vertex_count)
        {
            output << "Invalid vertex index. Use 0 through "
                   << vertex_count - 1 << ".\n";
            return;
        }

        if (weight < 0)
        {
            output << "Dijkstra requires nonnegative edge weights.\n";
            return;
        }

        graph[from].push_back({to, weight});
        graph[to].push_back({from, weight});
    }

    int source{};

    output << "\nStarting vertex: ";

    if (!read_integer(input, source) ||
        source < 0 || source >= vertex_count)
    {
        output << "Invalid starting vertex.\n";
        return;
    }

    // --------------------------------------------------
    // Display graph
    // --------------------------------------------------

    output << "\nWeighted Adjacency List:\n";

    for (int vertex = 0; vertex < vertex_count; ++vertex)
    {
        output << vertex << ": ";

        for (const auto& edge : graph[vertex])
        {
            output << "(" << edge.destination
                   << ", weight " << edge.weight << ") ";
        }

        output << "\n";
    }

    // --------------------------------------------------
    // Initialize distances and predecessors
    // --------------------------------------------------

    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> distance(vertex_count, INF);
    std::vector<int> predecessor(vertex_count, -1);

    // Min-priority queue:
    // smallest distance is always retrieved first.
    using QueueEntry = std::pair<long long, int>;

    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>
    > priority_queue;

    distance[source] = 0;
    priority_queue.push({0, source});

    output << "\nDijkstra Execution Trace:\n";
    output << "Starting at vertex " << source << ".\n\n";

    // --------------------------------------------------
    // Main algorithm
    // --------------------------------------------------

    while (!priority_queue.empty())
    {
        auto [current_distance, current_vertex] =
            priority_queue.top();

        priority_queue.pop();

        output << "Examining vertex " << current_vertex
               << " with distance " << current_distance << ".\n";

        // Ignore outdated queue entries.
        if (current_distance != distance[current_vertex])
        {
            output << "  Skipping outdated entry.\n";
            continue;
        }

        // Examine every outgoing edge.
        for (const auto& edge : graph[current_vertex])
        {
            int neighbor = edge.destination;
            long long new_distance =
                current_distance + edge.weight;

            output << "  Checking edge "
                   << current_vertex << " -> " << neighbor
                   << " (weight " << edge.weight << ").\n";

            // Relaxation:
            // Is this route cheaper than the known route?
            if (new_distance < distance[neighbor])
            {
                output << "    Improved distance: "
                       << distance[neighbor] << " -> "
                       << new_distance << ".\n";

                distance[neighbor] = new_distance;
                predecessor[neighbor] = current_vertex;

                priority_queue.push(
                    {new_distance, neighbor}
                );
            }
            else
            {
                output << "    No improvement.\n";
            }
        }

        output << "\n";
    }

    // --------------------------------------------------
    // Results and path reconstruction
    // --------------------------------------------------

    output << "Shortest Paths from Vertex "
           << source << ":\n\n";

    for (int vertex = 0; vertex < vertex_count; ++vertex)
    {
        output << "Vertex " << vertex << ": ";

        if (distance[vertex] == INF)
        {
            output << "Unreachable\n";
            continue;
        }

        output << "Distance = " << distance[vertex];

        // Reconstruct the path by following predecessors.
        std::vector<int> path;

        int current = vertex;

        while (current != -1)
        {
            path.push_back(current);
            current = predecessor[current];
        }

        std::reverse(path.begin(), path.end());

        output << " | Path: ";

        for (std::size_t i = 0; i < path.size(); ++i)
        {
            output << path[i];

            if (i + 1 < path.size())
            {
                output << " -> ";
            }
        }

        output << "\n";
    }

    output << "\nDIJKSTRA COMPLETE\n";
}
