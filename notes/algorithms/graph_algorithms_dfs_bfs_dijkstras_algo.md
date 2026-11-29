# Graph Algorithms: BFS, DFS, and Dijkstra

A compact reference for graph traversal and shortest paths.

## 1. Graph terminology

A **graph** consists of vertices (nodes) connected by edges. Edges may
be directed or undirected, and may carry weights such as distance or
cost.

A common representation is an **adjacency list**: each vertex stores its
neighbors. For a weighted graph, store `(neighbor, weight)` pairs.

Example:

``` text
A: B, C
B: A, D
C: A, D
D: B, C
```

## 2. Breadth-First Search (BFS)

**BFS explores in distance layers:** it visits the start vertex, then
all vertices one edge away, then all vertices two edges away, and so on.

It uses a **FIFO queue** (first in, first out).

### Procedure

1.  Mark the start vertex visited and enqueue it.
2.  While the queue is not empty:
    1.  Dequeue the front vertex and process it.
    2.  For each unvisited neighbor, mark it visited and enqueue it.

Mark a vertex visited when it is enqueued, so it is not added
repeatedly.

### Pseudocode

``` text
BFS(graph, start):
    visited = {start}
    queue = [start]

    while queue is not empty:
        current = queue.dequeue()
        process(current)

        for neighbor in graph[current]:
            if neighbor not in visited:
                visited.add(neighbor)
                queue.enqueue(neighbor)
```

### Example

``` text
A: B, C
B: D, E
C: F
D: -
E: -
F: -
```

Starting at `A`, one possible BFS order is:

``` text
A, B, C, D, E, F
```

BFS discovers the whole current distance layer before proceeding to the
next.

**Use it for:** shortest paths in unweighted graphs, reachability, and
finding vertices within a given number of edges.

**Time:** `O(V + E)` with an adjacency list. **Extra space:** `O(V)`.

------------------------------------------------------------------------

## 3. Depth-First Search (DFS)

**DFS follows one path as deeply as possible before backtracking.**

It uses a **stack**, either explicitly or through recursion (the call
stack).

### Recursive pseudocode

``` text
DFS(graph, current, visited):
    visited.add(current)
    process(current)

    for neighbor in graph[current]:
        if neighbor not in visited:
            DFS(graph, neighbor, visited)
```

Call it with:

``` text
visited = {}
DFS(graph, start, visited)
```

### Example

Using the same graph and examining neighbors in the listed order, one
possible DFS order is:

``` text
A, B, D, E, C, F
```

DFS follows `A -> B -> D`, then backtracks to `B` and explores `E`,
before returning to `A` and exploring `C`.

The exact order depends on neighbor ordering.

**Use it for:** connected components, reachability, cycle detection
(with appropriate handling), backtracking, and topological sorting of
directed acyclic graphs.

**Time:** `O(V + E)` with an adjacency list. **Extra space:** `O(V)` for
visited state and stack/recursion.

------------------------------------------------------------------------

## 4. Dijkstra's Algorithm

**Dijkstra finds shortest paths from one source vertex to every
reachable vertex in a weighted graph, provided all edge weights are
nonnegative.**

Unlike BFS, it does not prioritize the number of edges. It prioritizes
the vertex with the **smallest currently known total distance from the
source**.

It uses:

-   `dist`: the best distance currently known from the source to each
    vertex.
-   A **min-priority queue**: selects the vertex with the smallest
    tentative distance.
-   `previous`: optionally records the predecessor used to reconstruct
    each shortest path.

### The key operation: relaxation

Suppose the best known distance to `u` is `dist[u]`, and an edge from
`u` to `v` has weight `w`.

The candidate route to `v` through `u` is:

``` text
candidate = dist[u] + w
```

If it improves the known distance, update it:

``` text
if candidate < dist[v]:
    dist[v] = candidate
    previous[v] = u
```

This is called **relaxing an edge**.

### Procedure

1.  Set every distance to infinity; set the source distance to `0`.
2.  Push `(0, source)` into a min-priority queue.
3.  While the queue is not empty:
    1.  Remove the entry with the smallest distance.
    2.  If its distance is greater than the current `dist` for that
        vertex, skip it (it is stale).
    3.  For each outgoing edge `(current, neighbor, weight)`, calculate
        a candidate distance.
    4.  If the candidate is smaller than `dist[neighbor]`, update the
        distance and predecessor, then push the improved pair into the
        queue.
4.  When the queue is empty, the distances are shortest distances from
    the source to all reachable vertices.

### Pseudocode

``` text
DIJKSTRA(graph, source):
    for each vertex v:
        dist[v] = infinity
        previous[v] = none

    dist[source] = 0
    priority_queue.push((0, source))

    while priority_queue is not empty:
        (current_distance, current) = priority_queue.pop_min()

        if current_distance > dist[current]:
            continue

        for each (neighbor, weight) in graph[current]:
            candidate = dist[current] + weight

            if candidate < dist[neighbor]:
                dist[neighbor] = candidate
                previous[neighbor] = current
                priority_queue.push((candidate, neighbor))

    return dist, previous
```

The stale-entry check is useful with a standard priority queue that does
not support decrease-key. Rather than modifying an existing queue entry,
push the improved distance and ignore outdated entries when they are
popped.

### Worked example

Consider this weighted, undirected graph:

``` text
A --4-- B
|       |
2       5
|       |
C --1-- B

C --8-- D
B --5-- D
```

Find shortest paths from `A`.

Initial distances:

``` text
A = 0
B = infinity
C = infinity
D = infinity
```

Process `A`:

``` text
B = 4
C = 2
```

The priority queue selects `C` next because `2` is smaller than `4`.

Process `C`:

``` text
B through C = 2 + 1 = 3
D through C = 2 + 8 = 10
```

The distance to `B` improves from `4` to `3`.

The queue now selects `B`.

Process `B`:

``` text
D through B = 3 + 5 = 8
```

The distance to `D` improves from `10` to `8`.

Final distances:

``` text
A = 0
C = 2
B = 3
D = 8
```

Shortest path to `D`:

``` text
A -> C -> B -> D
```

Total weight: `2 + 1 + 5 = 8`.

**The key idea:** Dijkstra repeatedly settles the reachable vertex with
the smallest tentative distance, then tries to improve its neighbors.

**Use it for:** weighted shortest paths, routing, navigation, and
minimum-cost paths when edge weights are nonnegative.

**Time:** `O((V + E) log V)` with an adjacency list and binary min-heap
(often simplified to `O(E log V)` for connected graphs). **Space:**
`O(V + E)` including graph storage.

### Important limitation

Dijkstra requires **nonnegative edge weights**. Negative edges can
invalidate its greedy settling logic. For graphs that may contain
negative edges, consider Bellman-Ford. A reachable negative cycle means
a finite shortest path may not exist.

------------------------------------------------------------------------

## 5. Quick comparison

  -----------------------------------------------------------------------
  Algorithm         Main structure    What it           Shortest-path
                                      prioritizes       guarantee
  ----------------- ----------------- ----------------- -----------------
  BFS               FIFO queue        Next distance     Yes, in
                                      layer / fewest    unweighted graphs
                                      edges             

  DFS               Stack or          Continue down the No
                    recursion         current branch    

  Dijkstra          Min-priority      Lowest tentative  Yes, with
                    queue             total weight      nonnegative
                                                        weights
  -----------------------------------------------------------------------

Remember:

-   **BFS:** broad before deep.
-   **DFS:** deep before broad; backtrack when stuck.
-   **Dijkstra:** process the cheapest known route first; relax edges to
    improve distances.

