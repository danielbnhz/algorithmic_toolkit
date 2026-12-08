
#pragma once

#include <iostream>

// A node contains a value and a pointer to the next node.
struct Node
{
    int data{};
    Node* next{nullptr};
};

// Algorithm interface
void run_linked_list_reversal(std::istream& input, std::ostream& output);
