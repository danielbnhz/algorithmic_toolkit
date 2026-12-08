# C++ Linked Lists: Traversal, Pointers, and Reversal

## 1. The Node structure

A singly linked list consists of individual nodes. Each node stores:

- A data value.
- A pointer to the next node.

In C++, we can define a node using a `struct`:

```cpp
struct Node {
    int data;
    Node* next;
};
```

`Node* next` is a pointer to another `Node` object.

The `head` pointer identifies the first node in the list.

Example construction:

```cpp
Node* head = new Node{10, nullptr};

head->next = new Node{20, nullptr};
head->next->next = new Node{30, nullptr};
head->next->next->next = new Node{40, nullptr};
```

The resulting structure:

```text
head
 |
 v
[10] -> [20] -> [30] -> [40] -> nullptr
```

**Important syntax:**

- `current` accesses a pointer variable.
- `current->data` accesses the data member of the pointed-to object.
- `current->next` accesses the next-node pointer.
- `current = current->next` advances the traversal pointer.

The `->` operator is shorthand for dereferencing a pointer and accessing a member:

```cpp
current->next;

// Equivalent to:
(*current).next;
```

## 2. Condition-controlled traversal

A linked list is commonly traversed using a `while` loop.

```cpp
Node* current = head;

while (current != nullptr) {
    std::cout << current->data << '\n';

    current = current->next;
}
```

This is called iterative traversal.

The loop continues as long as `current` points to a valid node.

When `current` reaches `nullptr`, the loop terminates.

### Two types of iteration

**Count-controlled iteration:**

```cpp
for (int i = 0; i < n; ++i) {
    // Execute n times.
}
```

The number of iterations is determined by a counter.

**Condition-controlled iteration:**

```cpp
while (current != nullptr) {
    // Process current node.
    current = current->next;
}
```

The number of iterations depends on the state of the data structure.

This is sometimes described as sentinel-terminated traversal: `nullptr` acts as the terminating sentinel.

Both approaches are iterative. Neither is inherently recursive.

### Iteration versus recursion

Recursive traversal:

```cpp
void traverse(Node* current) {
    if (current == nullptr)
        return;

    std::cout << current->data << '\n';

    traverse(current->next);
}
```

The recursive function calls itself with the next node.

The iterative implementation instead updates a pointer inside a loop.

| Property | Iteration | Recursion |
|---|---|---|
| Mechanism | Loop | Function calls |
| Progression | Pointer reassignment | Function arguments |
| Termination | Loop condition | Base case |
| Auxiliary memory | O(1) | O(n) |
| Time complexity | O(n) | O(n) |

Both implementations traverse the same nodes in the same order.

## 3. Reversing a singly linked list

Reversing a linked list requires changing the direction of its pointers.

Original:

```text
10 -> 20 -> 30 -> 40 -> nullptr
```

Reversed:

```text
40 -> 30 -> 20 -> 10 -> nullptr
```

We can accomplish this iteratively using three pointers.

```cpp
Node* previous = nullptr;
Node* current = head;
Node* next = nullptr;
```

Their responsibilities:

- `previous`: Tracks the previously processed node.
- `current`: Identifies the node currently being processed.
- `next`: Temporarily preserves the next node before modifying the current link.

### Reversal algorithm

```cpp
Node* reverse(Node* head) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr) {

        Node* next = current->next;

        current->next = previous;

        previous = current;
        current = next;
    }

    return previous;
}
```

Update the external head pointer:

```cpp
head = reverse(head);
```

### Understanding the operations

**1. Preserve the forward connection**

```cpp
Node* next = current->next;
```

We save the next node before overwriting the existing pointer.

Without this operation, we would lose our reference to the remaining list.

**2. Reverse the current connection**

```cpp
current->next = previous;
```

The current node now points backward instead of forward.

**3. Advance the previous pointer**

```cpp
previous = current;
```

The current node becomes the previously processed node.

**4. Advance the current pointer**

```cpp
current = next;
```

We move to the next unprocessed node.

These operations repeat until `current == nullptr`.

At termination, `previous` identifies the new head.

### Complexity

| Metric | Complexity |
|---|---|
| Time | O(n) |
| Auxiliary space | O(1) |

The original nodes are reused. No additional linked list is allocated.

## 4. The sliding-window analogy

Reversal can be understood as a moving pointer window.

The three pointers represent a small amount of local state:

```text
previous       current       next
    |              |           |
    v              v           v
   [10]   ->      [20]   ->   [30]   -> [40]
```

The algorithm repeatedly:

1. Preserves the next node.
2. Modifies the current node's connection.
3. Advances the previous pointer.
4. Advances the current pointer.

The window moves forward through the list.

This is similar to a sliding-window technique in the broader sense that a limited set of references tracks a moving portion of a data structure.

However, this is more precisely called **multi-pointer traversal with rolling state**. Unlike a conventional fixed-width sliding window, the pointers do not necessarily represent a fixed number of consecutive elements for an entire algorithm.

## 5. Complexity summary

| Operation | Time | Auxiliary space |
|---|---:|---:|
| Iterative traversal | O(n) | O(1) |
| Recursive traversal | O(n) | O(n) |
| Iterative reversal | O(n) | O(1) |
| Recursive reversal | O(n) | O(n) |

## 6. Important concepts to retain

- A linked list is a chain of dynamically allocated nodes.
- `Node*` represents a pointer to a node.
- `->` accesses members through a pointer.
- `current->next` identifies the next node.
- `nullptr` represents the absence of a next node.
- Condition-controlled traversal terminates based on the state of the structure.
- Recursion involves repeated function invocation, not merely repeated execution.
- Reversing a list requires preserving references before overwriting links.
- Three pointers (`previous`, `current`, and `next`) provide the necessary rolling state.

**Central idea:** A linked list is manipulated by changing references between objects. Unlike an array, its logical ordering is established through pointers rather than contiguous memory positions.