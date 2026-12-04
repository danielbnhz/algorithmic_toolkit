
#include "kmp.h"

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

// --------------------------------------------------
// Configuration
// --------------------------------------------------

constexpr std::size_t MAX_ELEMENTS = 625;

// --------------------------------------------------
// LPS Construction
// --------------------------------------------------

std::vector<int> build_lps(
    const std::string& pattern,
    std::ostream& output)
{
    const int n = static_cast<int>(pattern.size());

    std::vector<int> lps(n, 0);

    int length = 0;
    int i = 1;

    output << "\n====================================\n";
    output << "LPS TABLE CONSTRUCTION\n";
    output << "====================================\n";

    output << "Pattern: " << pattern << "\n\n";

    while (i < n)
    {
        output << "Examining pattern[" << i << "] = '"
               << pattern[i] << "'\n";

        output << "Current prefix length: "
               << length << "\n";

        if (pattern[i] == pattern[length])
        {
            ++length;
            lps[i] = length;

            output << "MATCH: '" << pattern[i] << "'\n";
            output << "LPS[" << i << "] = " << length << "\n";

            ++i;
        }
        else
        {
            output << "MISMATCH: '" << pattern[i]
                   << "' != '" << pattern[length] << "'\n";

            if (length != 0)
            {
                int previous_length = lps[length - 1];

                output << "Fallback: " << length
                       << " -> " << previous_length << "\n";

                length = previous_length;
            }
            else
            {
                lps[i] = 0;

                output << "No matching prefix to retain.\n";
                output << "LPS[" << i << "] = 0\n";

                ++i;
            }
        }

        output << "LPS: ";

        for (int value : lps)
        {
            output << value << " ";
        }

        output << "\n\n";
    }

    output << "LPS construction complete.\n";

    output << "\nFinal LPS table:\n";

    for (int index = 0; index < n; ++index)
    {
        output << "[" << index << "] "
               << pattern[index]
               << " -> " << lps[index] << "\n";
    }

    return lps;
}

// --------------------------------------------------
// KMP Search
// --------------------------------------------------

void kmp_search(
    const std::string& text,
    const std::string& pattern,
    const std::vector<int>& lps,
    std::ostream& output)
{
    const int n = static_cast<int>(text.size());
    const int m = static_cast<int>(pattern.size());

    int i = 0;
    int j = 0;

    std::vector<int> matches;

    output << "\n====================================\n";
    output << "KMP SEARCH EXECUTION\n";
    output << "====================================\n";

    output << "Text:    " << text << "\n";
    output << "Pattern: " << pattern << "\n\n";

    while (i < n)
    {
        output << "Text[" << i << "] = '" << text[i] << "'";

        if (text[i] == pattern[j])
        {
            output << " | MATCH\n";

            ++i;
            ++j;

            output << "  Text index: " << i
                   << " | Pattern index: " << j << "\n";

            // Entire pattern has matched.
            if (j == m)
            {
                int match_position = i - j;

                matches.push_back(match_position);

                output << "\n  PATTERN FOUND at index "
                       << match_position << "\n";

                // Retain possible overlapping matches.
                j = lps[j - 1];

                output << "  Resume pattern index at "
                       << j << " using LPS.\n\n";
            }
        }
        else
        {
            output << " | MISMATCH";

            if (j != 0)
            {
                int previous_j = j;

                j = lps[j - 1];

                output << "\n  Fallback: pattern index "
                       << previous_j << " -> " << j << "\n";

                output << "  Text index remains at "
                       << i << ".\n";
            }
            else
            {
                output << "\n  No prefix to retain.\n";

                ++i;

                output << "  Advancing text index to "
                       << i << ".\n";
            }
        }

        output << "\n";
    }

    // --------------------------------------------------
    // Results
    // --------------------------------------------------

    output << "====================================\n";
    output << "SEARCH RESULTS\n";
    output << "====================================\n";

    if (matches.empty())
    {
        output << "No occurrences found.\n";
    }
    else
    {
        output << "Occurrences found: "
               << matches.size() << "\n";

        for (int position : matches)
        {
            output << "Match at index "
                   << position << "\n";
        }
    }
}

// --------------------------------------------------
// Algorithm Interface
// --------------------------------------------------

void run_kmp(
    std::istream& input,
    std::ostream& output)
{
    std::string text;
    std::string pattern;


    output << "Enter text to search:\n";

    if (!std::getline(input, text))
    {
        output << "Unable to read text.\n";
        return;
    }

    output << "Enter search pattern:\n";

    if (!std::getline(input, pattern))
    {
        output << "Unable to read pattern.\n";
        return;
    }

    if (text.empty() || pattern.empty())
    {
        output << "Text and pattern must not be empty.\n";
        return;
    }

    if (text.size() > MAX_ELEMENTS ||
        pattern.size() > MAX_ELEMENTS)
    {
        output << "Input exceeds the "
               << MAX_ELEMENTS << " character limit.\n";
        return;
    }

    // Build the LPS table before searching.
    std::vector<int> lps = build_lps(pattern, output);

    // Perform the actual search.
    kmp_search(text, pattern, lps, output);
}
