# Fast Autocomplete Search Engine using Compressed Burst Trie

## Overview
This project implements a high-performance autocomplete search engine using a Compressed Burst Trie (CBT) data structure. The system efficiently stores and retrieves string data with prefix-based search capabilities, returning the top 10 matching results.

## Key Features
- **Compressed Burst Trie Data Structure**: Optimized memory usage with compressed edges
- **Fast Prefix Search**: Efficient autocomplete functionality
- **Case-Insensitive Matching**: Handles uppercase/lowercase seamlessly
- **Dynamic Structure**: Automatically adjusts trie structure for optimal performance
- **Top-K Results**: Returns sorted top 10 matches for any prefix

## Compressed Burst Trie - Fast Autocomplete Search Engine

A high-performance autocomplete search engine implementation using a Compressed Burst Trie data structure.

## Features

- **Fast Insertion**: O(m) time complexity where m is the word length
- **Fast Search**: O(m) time complexity for exact word search
- **Fast Deletion**: O(m) time complexity for word removal
- **Autocomplete**: O(m + k) time complexity where m is prefix length and k is number of results
- **Space-Efficient**: Uses compressed paths to reduce memory overhead
- **Burst Mechanism**: Automatically bursts buckets when they exceed threshold for optimal performance

## Operations Supported

### 1. Insert Operation
- **Command**: `insert <word>`
- **Time Complexity**: O(m) where m is the length of the word
- **Description**: Adds a new word to the trie with automatic bursting when bucket size exceeds threshold

### 2. Delete Operation
- **Command**: `delete <word>`
- **Time Complexity**: O(m) where m is the length of the word
- **Description**: Removes a word from the trie if it exists

### 3. Search Operation
- **Command**: `search <word>`
- **Time Complexity**: O(m) where m is the length of the word
- **Description**: Checks if an exact word exists in the trie

### 4. Autocomplete Operation
- **Command**: Just type a prefix (e.g., `Ham`)
- **Time Complexity**: O(m + k) where m is prefix length and k is number of results
- **Description**: Returns up to 10 suggestions that start with the given prefix

## Bulk Insertion from data.txt

The program automatically loads all words from `data.txt` on startup:
- **Time Complexity**: O(n × m) where n is the number of words and m is the average word length
- **Performance**: Displays total insertion time, average time per word, and total words loaded

## How to Build

```bash
g++ -std=c++11 -O2 -o autocomplete main.cpp compressed_burst_trie.cpp
```

## How to Run

```bash
./autocomplete
```

Or with test input:
```bash
Get-Content test_operations.txt | ./autocomplete
```

## Example Usage

```
Loading data from data.txt...
Successfully loaded 93 items into the trie.
Total insertion time: 1156 microseconds
Average insertion time per item: 12 microseconds
Time Complexity: O(n * m) where n = 93 words, m = average word length

=== Fast Autocomplete Search Engine ===
Commands:
  1. Type a prefix to get autocomplete suggestions
  2. 'search <word>' to search for exact word
  3. 'insert <word>' to insert a new word
  4. 'delete <word>' to delete a word
  5. 'quit' or 'exit' to exit

Enter command: Ham
Top 1 suggestions:
1. hamlet
Autocomplete time: 0 microseconds
Time Complexity: O(m + k) where m = prefix length (3), k = results (1)

Enter command: search Hamlet
Word 'Hamlet' found in trie!
Search time: 0 microseconds
Time Complexity: O(m) where m = word length (6)

Enter command: insert NewBook
Word 'NewBook' inserted successfully!
Insertion time: 0 microseconds
Time Complexity: O(m) where m = word length (7)

Enter command: delete Hamlet
Word 'Hamlet' deleted successfully!
Deletion time: 0 microseconds
Time Complexity: O(m) where m = word length (6)
```

## Time Complexity Summary

| Operation | Time Complexity | Description |
|-----------|----------------|-------------|
| Insert | O(m) | m = word length |
| Delete | O(m) | m = word length |
| Search | O(m) | m = word length |
| Autocomplete | O(m + k) | m = prefix length, k = results returned |
| Bulk Insert (n words) | O(n × m) | n = number of words, m = avg word length |

## Data Structure Details

- **Compressed Paths**: Reduces space by storing common prefixes as single nodes
- **Bucket Threshold**: 5 items (configurable)
- **Burst Mechanism**: Automatically splits buckets when threshold exceeded
- **Case-Insensitive**: All operations convert to lowercase for consistent matching

## Files

- `compressed_burst_trie.hpp` - Header file with class definition
- `compressed_burst_trie.cpp` - Implementation of all trie operations
- `main.cpp` - Interactive interface with time measurements
- `data.txt` - Sample data file with book titles
- `test_operations.txt` - Test script for automated testing Explained

### What is a Burst Trie?
A Burst Trie is a trie variant that combines the benefits of tries (fast prefix search) with space efficiency. It uses "buckets" at nodes to store multiple strings and "bursts" these buckets into proper trie nodes when they become too large.

### How Compressed Burst Trie Works

#### Node Structure
Each node contains:
- `fragment`: A compressed substring (not just single characters)
- `bucket`: A vector storing remaining parts of strings
- `children`: Pointers to child nodes

#### Key Operations

1. **Insertion**:
   - Traverse the trie matching compressed fragments
   - When no match found, add to current node's bucket
   - If bucket exceeds threshold (5 items), trigger bursting

2. **Bursting Mechanism**:
   - When a node's bucket size exceeds the threshold (5)
   - Create new child nodes based on the first character of each string in the bucket
   - Distribute remaining strings to appropriate child nodes
   - This process may recurse if child nodes also need bursting

3. **Prefix Search**:
   - Traverse the trie matching the prefix with compressed fragments
   - Collect all complete words from the target node and its descendants
   - Return top 10 sorted results

### Complexity Analysis

- **Space Complexity**: O(N) where N is total characters stored
- **Insertion Time**: O(L) average case, where L is string length
- **Search Time**: O(L + M) where M is number of matches
- **Prefix Search**: O(P + K log K) where P is prefix length and K is number of results

### Advantages over Standard Trie

1. **Memory Efficiency**: Compressed edges reduce node count
2. **Cache Performance**: Fewer pointer dereferences
3. **Adaptive Structure**: Automatically optimizes based on data distribution
4. **Balanced Performance**: Good trade-off between search speed and memory usage

## Project Structure
autocomplete_project/
├── compressed_burst_trie.hpp # Class declaration
├── compressed_burst_trie.cpp # Method implementations
├── main.cpp # Interactive program
├── data.txt # Sample book titles (80 items)
└── README.md # This documentation


## How to Build and Run

### Compilation
```bash
g++ -std=c++11 -O2 -o autocomplete main.cpp compressed_burst_trie.cpp

```
### Execution 
./autocomplete

### Usage Example
Enter prefix: the
Top 10 suggestions:
1. the adventures of huckleberry finn
2. the adventures of tom sawyer
3. the book of lost tales
4. the brothers karamazov
5. the canterbury tales
6. the catcher in the rye
7. the children of hurin
8. the chronicles of narnia
9. the count of monte cristo
10. the dark tower

# Implementation Details

## Case Handling
- All operations are **case-insensitive**.  
- Input strings are converted to **lowercase** before processing.

## Bucket Management
- **Initial bucket threshold:** `5` items  
- **Bursting strategy:**
  - New nodes are created based on the **first differing character**.
  - Buckets are recursively burst to ensure a **balanced structure**.
- Helps maintain fast insertions and efficient prefix searches.

## Memory Management
- Uses **smart pointers (`std::unique_ptr`)** to:
  - Avoid manual `delete`
  - Prevent memory leaks
  - Provide exception-safe automatic cleanup

## Sample Data
- The included `data.txt` contains **80 book titles**
- Includes:
  - classical literature  
  - science fiction  
  - fantasy genres  
- Useful for testing diverse autocomplete behavior.

---

# Extensions and Modifications

## Possible Improvements
- **Weighted Suggestions:**  
  Rank autocomplete results based on frequency of search.
- **Fuzzy Matching:**  
  Handle typos or approximate matches.
- **Persistent Storage:**  
  Option to save/load the trie structure to/from disk.
- **Concurrent Access:**  
  Add thread-safety for multi-threaded applications.

## Parameter Tuning
- Adjust `BUCKET_THRESHOLD` for different performance needs.
- Modify the result limit (default: **10 suggestions**).
- Add custom sorting criteria (alphabetical, frequency-based, etc.).

---

# Conclusion
This **Compressed Burst Trie** implementation provides an efficient and scalable solution for building **autocomplete functionality**. It delivers:

- Excellent **time and space complexity**
- **Adaptive structure** due to bursting mechanism
- **Low memory footprint** from compressed edges
- Clean, academic-quality code suitable for demonstration and extension

The combination of compressed paths and dynamic bursting makes this trie robust across varied datasets and usage patterns.

---

# Complete Implementation Notes

This project offers a **full, self-contained implementation** of a Compressed Burst Trie designed for autocomplete features.

## Key Features
1. **Memory Efficient**  
   Stores substrings on edges instead of single characters.

2. **Self-Balancing**  
   Automatically bursts nodes to maintain optimal structure.

3. **Case Insensitive**  
   Handles mixed-case input seamlessly.

4. **Well-Tested**  
   Includes 80 diverse book titles for thorough testing.

5. **Educational**  
   Clean, commented C++ code ideal for academic projects.

---

