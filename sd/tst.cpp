#include<bits/stdc++.h>
#include "compressed_burst_trie.hpp"

using namespace std;
using namespace chrono;

int main() {
    // Test with 370000 words
    int numWords = 370000;
    int numQueries = 100000;
    
    cout << "Performance Comparison Test\n";
    cout << "============================\n\n";
    
    // Generate random words
    cout << "Generating " << numWords << " random words...\n";
    vector<string> words;
    for(int i = 0; i < numWords; i++) {
        string word = "";
        int len = 5 + rand() % 10;
        for(int j = 0; j < len; j++) {
            word += 'a' + rand() % 26;
        }
        words.push_back(word);
    }
    
    // ============ INSERTION TEST ============
    cout << "\n=== INSERTION TIME TEST ===\n";
    
    // Test 1: Compressed Burst Trie
    CompressedBurstTrie trie;
    auto start = high_resolution_clock::now();
    for(const auto& word : words) {
        trie.insert(word);
    }
    auto end = high_resolution_clock::now();
    auto trie_insert = duration_cast<milliseconds>(end - start).count();
    cout << "Compressed Burst Trie: " << trie_insert << " ms\n";
    
    // Test 2: std::set
    set<string> stdSet;
    start = high_resolution_clock::now();
    for(const auto& word : words) {
        stdSet.insert(word);
    }
    end = high_resolution_clock::now();
    auto set_insert = duration_cast<milliseconds>(end - start).count();
    cout << "std::set: " << set_insert << " ms\n";
    
    // Test 3: std::unordered_set
    unordered_set<string> stdUnorderedSet;
    start = high_resolution_clock::now();
    for(const auto& word : words) {
        stdUnorderedSet.insert(word);
    }
    end = high_resolution_clock::now();
    auto unordered_insert = duration_cast<milliseconds>(end - start).count();
    cout << "std::unordered_set: " << unordered_insert << " ms\n";
    
    // ============ SEARCH TEST ============
    cout << "\n=== SEARCH TIME TEST ===\n";
    
    // Generate random search queries
    cout << "Generating " << numQueries << " random queries...\n";
    vector<string> queries;
    for(int i = 0; i < numQueries; i++) {
        queries.push_back(words[rand() % words.size()]);
    }
    
    // Test 1: Compressed Burst Trie
    start = high_resolution_clock::now();
    for(const auto& query : queries) {
        trie.search(query);
    }
    end = high_resolution_clock::now();
    auto trie_search = duration_cast<milliseconds>(end - start).count();
    cout << "Compressed Burst Trie: " << trie_search << " ms\n";
    
    // Test 2: std::set
    start = high_resolution_clock::now();
    for(const auto& query : queries) {
        stdSet.find(query);
    }
    end = high_resolution_clock::now();
    auto set_search = duration_cast<milliseconds>(end - start).count();
    cout << "std::set: " << set_search << " ms\n";
    
    // Test 3: std::unordered_set
    start = high_resolution_clock::now();
    for(const auto& query : queries) {
        stdUnorderedSet.find(query);
    }
    end = high_resolution_clock::now();
    auto unordered_search = duration_cast<milliseconds>(end - start).count();
    cout << "std::unordered_set: " << unordered_search << " ms\n";
    
    // ============ OUTPUT FOR PYTHON GRAPH ============
    cout << "\n=== RESULTS FOR PYTHON GRAPH ===\n";
    cout << "INSERTION_TIMES = [" << trie_insert << ", " << set_insert << ", " << unordered_insert << "]\n";
    cout << "SEARCH_TIMES = [" << trie_search << ", " << set_search << ", " << unordered_search << "]\n";
    cout << "LABELS = ['Compressed Burst Trie', 'std::set', 'std::unordered_set']\n";
    
    return 0;
}
