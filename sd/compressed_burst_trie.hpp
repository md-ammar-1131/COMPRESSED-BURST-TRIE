#ifndef COMPRESSED_BURST_TRIE_HPP
#define COMPRESSED_BURST_TRIE_HPP

#include "headers.h"

using namespace std;

struct TrieNode {
    string fragment;
    vector<string> bucket;
    vector<unique_ptr<TrieNode>> children;
    
    TrieNode(const string& frag = "") : fragment(frag) {}
};

struct CompressedBurstTrie {
    unique_ptr<TrieNode> root;
    static const size_t BUCKET_THRESHOLD = 5;
    
    CompressedBurstTrie();
    
    void insert(const string& word);
    bool remove(const string& word);
    bool search(const string& word) const;
    vector<string> startsWith(const string& prefix) const;
    
private:
    void toLowerCase(string& str) const;
    void burstNode(TrieNode* node);
    void collectWords(const TrieNode* node, const string& prefix, 
                     vector<string>& results) const;
    void collectWordsWithPrefix(const TrieNode* node, const string& builtPrefix,
                               const string& remainingPrefix,
                               vector<string>& results) const;
    void splitAndInsert(TrieNode* node, const string& word, 
                       size_t commonPrefixLen);
    bool deleteFromNode(TrieNode* node, const string& word, size_t pos);
};

#endif