
#include "reversal.h"

#include <memory>
#include <vector>
#include <sstream>
// --------------------------------------------------
// Display a linked chain
// --------------------------------------------------

void print_chain(const Node* current, std::ostream& output)
{
    while (current != nullptr)
    {
        output << current->data << " -> ";
        current = current->next;
    }

    output << "nullptr\n";
}

// --------------------------------------------------
// Reversal with pointer-state tracing
// --------------------------------------------------

Node* reverse_with_trace(Node* head, std::ostream& output)
{
    Node* previous = nullptr;
    Node* current = head;

    int step = 1;

    output << "Starting reversal:\n\n";

    while (current != nullptr)
    {
        // Preserve the original forward link.
        Node* next = current->next;

        output << "Step " << step++ << "\n";

        output << "  previous: ";
        if (previous != nullptr)
            output << previous->data;
        else
            output << "nullptr";

        output << "\n  current:  " << current->data;

        output << "\n  next:     ";
        if (next != nullptr)
            output << next->data;
        else
            output << "nullptr";

        output << "\n";

        // Reverse the current node's pointer.
        current->next = previous;

        // Advance both pointers.
        previous = current;
        current = next;

        output << "  Reversed portion: ";
        print_chain(previous, output);

        output << "  Remaining portion: ";
        print_chain(current, output);

        output << "\n";
    }

    output << "Reversal complete.\n";

    return previous;
}

// --------------------------------------------------
// Algorithm entry point
// --------------------------------------------------

void run_linked_list_reversal(
    std::istream& input,
    std::ostream& output)
{
    int count{};

    output << "Number of nodes: ";

    if (!(input >> count) || count < 0)
    {
        output << "Invalid node count.\n";
        return;
    }

    std::vector<int> values(count);

    output << "Enter " << count << " integer values (one per line):\n";

    for (int& value : values)
    {
        std::string line;

        output << "> ";

        if (!std::getline(input >> std::ws, line))
        {
            output << "Input closed.\n";
            return;
        }

        std::istringstream parser(line);
        char extra{};

        if (!(parser >> value) || (parser >> extra))
        {
            output << "Invalid input. Enter exactly one integer.\n";
            return;
        }
    }
    // Own the nodes safely while keeping their links as raw pointers.
    std::vector<std::unique_ptr<Node>> storage;
    storage.reserve(count);

    for (int value : values)
    {
        storage.push_back(std::make_unique<Node>(
            Node{value, nullptr}
        ));
    }

    // Connect the nodes.
    for (int i = 0; i + 1 < count; ++i)
    {
        storage[i]->next = storage[i + 1].get();
    }

    Node* head = count > 0 ? storage[0].get() : nullptr;

    output << "\nOriginal list:\n";
    print_chain(head, output);

    output << "\n";

    head = reverse_with_trace(head, output);

    output << "\nFinal reversed list:\n";
    print_chain(head, output);
}
