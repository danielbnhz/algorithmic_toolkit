# Knuth–Morris–Pratt (KMP) String Searching

## 1. Purpose

Knuth–Morris–Pratt (KMP) is a string-searching algorithm that locates occurrences of a pattern within a larger text.

Given:

- **Text:** the string being searched.
- **Pattern:** the sequence of characters we're looking for.

The objective is to find the starting index of the pattern within the text, or determine that no match exists.

Unlike naive string searching, KMP avoids repeatedly comparing characters that have already been matched.

## 2. The Core Idea

Consider searching for a pattern inside a text.

A naive approach compares characters from left to right. When a mismatch occurs, it shifts the pattern forward and starts comparing again.

This can result in redundant comparisons.

KMP improves this process by remembering information about the pattern itself.

It uses the pattern's **Longest Proper Prefix which is also a Suffix (LPS)**.

A proper prefix is a prefix that is not equal to the entire string.

For example, consider:

`ABAB`

Its prefixes include:

- `A`
- `AB`
- `ABA`

Its suffixes include:

- `B`
- `AB`
- `BAB`

The longest proper prefix that is also a suffix is `AB`.

Therefore, the LPS value for this complete substring is `2`.

## 3. The LPS Array

KMP preprocesses the pattern to construct an LPS array.

Each array position represents the length of the longest proper prefix that is also a suffix for the pattern substring ending at that position.

Example pattern:

`ABABC`

| Index | Character | LPS |
|---:|:---:|---:|
| 0 | A | 0 |
| 1 | B | 0 |
| 2 | A | 1 |
| 3 | B | 2 |
| 4 | C | 0 |

The resulting LPS array is:

`[0, 0, 1, 2, 0]`

This information tells the algorithm how much of the pattern can be retained after a mismatch.

## 4. How the Search Works

KMP maintains two indices:

- `i`: current position in the text.
- `j`: current position in the pattern.

When the characters match:

- Increment `i`.
- Increment `j`.

When the entire pattern matches:

- Record the starting position: `i - j`.
- Use the LPS array to determine where the next potential match begins.

When a mismatch occurs:

- If `j > 0`, update `j` to `LPS[j - 1]`.
- Otherwise, advance `i`.

The important distinction is that a mismatch does not necessarily require moving the text index backward.

Previously matched information is reused.

## 5. Complexity Analysis

Let:

- `n` = length of the text.
- `m` = length of the pattern.

| Operation | Time Complexity |
|---|---|
| Construct LPS array | O(m) |
| Search the text | O(n) |
| Total | O(n + m) |
| Auxiliary space | O(m) |

KMP achieves linear-time searching by avoiding redundant character comparisons.

## 6. Implementation Considerations

A practical C++ implementation should consider:

- Empty text.
- Empty pattern.
- Pattern longer than text.
- Pattern matching at index zero.
- Pattern matching at the end of the text.
- Multiple occurrences.
- No matching occurrence.
- Repeated characters.
- Overlapping matches.

The implementation can return a vector of matching indices rather than stopping at the first occurrence.

## 7. Why This Matters

KMP is particularly relevant to text-processing applications.

For example, a PDF reader can extract document contents into a string and use a substring-search algorithm to locate requested phrases.

KMP provides a useful foundation for understanding how more sophisticated text-searching systems avoid unnecessary work.

**Central principle:** Use information from previous comparisons to avoid repeating work that has already been completed.