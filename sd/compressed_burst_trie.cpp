#include "compressed_burst_trie.hpp"

CompressedBurstTrie::CompressedBurstTrie() {
    root = unique_ptr<TrieNode>(new TrieNode());
}

void CompressedBurstTrie::toLowerCase(string& str) const {
    transform(str.begin(), str.end(), str.begin(),
                  [](unsigned char c) { return tolower(c); });
}

void CompressedBurstTrie::insert(const string& word) {
    if (word.empty()) return;
    
    string processedWord = word;
    toLowerCase(processedWord);
    
    TrieNode* current = root.get();
    size_t pos = 0;
    
    while (pos < processedWord.length()) {
        bool foundChild = false;
        
        for (auto& child : current->children) {
            size_t commonLen = 0;
            size_t minLen = min(child->fragment.length(), 
                                   processedWord.length() - pos);
            
            while (commonLen < minLen && 
                   child->fragment[commonLen] == processedWord[pos + commonLen]) {
                commonLen++;
            }
            
            if (commonLen > 0) {
                if (commonLen == child->fragment.length()) {
                    current = child.get();
                    pos += commonLen;
                    foundChild = true;
                    break;
                } else {
                    splitAndInsert(child.get(), processedWord, commonLen);
                    return;
                }
            }
        }
        
        if (!foundChild) {
            current->bucket.push_back(processedWord.substr(pos));
            
            if (current->bucket.size() > BUCKET_THRESHOLD) {
                burstNode(current);
            }
            break;
        }
    }
}

void CompressedBurstTrie::splitAndInsert(TrieNode* node, 
                                       const string& word, 
                                       size_t commonPrefixLen) {
    auto newChild = unique_ptr<TrieNode>(
        new TrieNode(node->fragment.substr(commonPrefixLen)));
    
    newChild->bucket = move(node->bucket);
    newChild->children = move(node->children);
    
    node->fragment = node->fragment.substr(0, commonPrefixLen);
    node->children.clear();
    node->children.push_back(move(newChild));
    
    string remainingWord = word.substr(commonPrefixLen);
    if (!remainingWord.empty()) {
        node->children.back()->bucket.push_back(remainingWord);
        
        if (node->children.back()->bucket.size() > BUCKET_THRESHOLD) {
            burstNode(node->children.back().get());
        }
    }
}

void CompressedBurstTrie::burstNode(TrieNode* node) {
    if (node->bucket.empty()) return;
    
    vector<string> tempBucket = move(node->bucket);
    node->bucket.clear();
    
    for (const auto& str : tempBucket) {
        if (str.empty()) continue;
        
        char firstChar = str[0];
        string remaining = str.substr(1);
        
        TrieNode* targetChild = nullptr;
        for (auto& child : node->children) {
            if (!child->fragment.empty() && child->fragment[0] == firstChar) {
                targetChild = child.get();
                break;
            }
        }
        
        if (targetChild == nullptr) {
            auto newChild = unique_ptr<TrieNode>(new TrieNode(string(1, firstChar)));
            targetChild = newChild.get();
            node->children.push_back(move(newChild));
        }
        
        if (!remaining.empty()) {
            targetChild->bucket.push_back(remaining);
            
            if (targetChild->bucket.size() > BUCKET_THRESHOLD) {
                burstNode(targetChild);
            }
        }
    }
}

bool CompressedBurstTrie::search(const string& word) const {
    if (word.empty()) return false;
    
    string processedWord = word;
    toLowerCase(processedWord);
    
    const TrieNode* current = root.get();
    size_t pos = 0;
    
    while (pos < processedWord.length()) {
        bool foundChild = false;
        
        for (const auto& child : current->children) {
            if (pos + child->fragment.length() <= processedWord.length() &&
                processedWord.compare(pos, child->fragment.length(), child->fragment) == 0) {
                current = child.get();
                pos += child->fragment.length();
                foundChild = true;
                break;
            }
        }
        
        if (!foundChild) {
            string remaining = processedWord.substr(pos);
            return find(current->bucket.begin(), current->bucket.end(), 
                           remaining) != current->bucket.end();
        }
    }
    
    return find(current->bucket.begin(), current->bucket.end(), "") != current->bucket.end();
}

bool CompressedBurstTrie::remove(const string& word) {
    if (word.empty()) return false;
    
    string processedWord = word;
    toLowerCase(processedWord);
    
    return deleteFromNode(root.get(), processedWord, 0);
}

bool CompressedBurstTrie::deleteFromNode(TrieNode* node, const string& word, size_t pos) {
    if (pos == word.length()) {
        auto it = find(node->bucket.begin(), node->bucket.end(), "");
        if (it != node->bucket.end()) {
            node->bucket.erase(it);
            return true;
        }
        return false;
    }
    
    string remaining = word.substr(pos);
    auto it = find(node->bucket.begin(), node->bucket.end(), remaining);
    if (it != node->bucket.end()) {
        node->bucket.erase(it);
        return true;
    }
    
    for (auto& child : node->children) {
        if (pos + child->fragment.length() <= word.length() &&
            word.compare(pos, child->fragment.length(), child->fragment) == 0) {
            return deleteFromNode(child.get(), word, pos + child->fragment.length());
        }
    }
    
    return false;
}

void CompressedBurstTrie::collectWords(const TrieNode* node, 
                                     const string& prefix,
                                     vector<string>& results) const {
    for (const auto& suffix : node->bucket) {
        results.push_back(prefix + suffix);
    }
    
    for (const auto& child : node->children) {
        collectWords(child.get(), prefix + child->fragment, results);
    }
}

void CompressedBurstTrie::collectWordsWithPrefix(const TrieNode* node,
                                                const string& builtPrefix,
                                                const string& remainingPrefix,
                                                vector<string>& results) const {
    if (remainingPrefix.empty()) {
        collectWords(node, builtPrefix, results);
        return;
    }
    
    for (const auto& suffix : node->bucket) {
        if (suffix.length() >= remainingPrefix.length() &&
            suffix.compare(0, remainingPrefix.length(), remainingPrefix) == 0) {
            results.push_back(builtPrefix + suffix);
        }
    }
    
    for (const auto& child : node->children) {
        if (child->fragment.empty()) continue;
        
        size_t commonLen = 0;
        size_t minLen = min(child->fragment.length(), remainingPrefix.length());
        
        while (commonLen < minLen && 
               child->fragment[commonLen] == remainingPrefix[commonLen]) {
            commonLen++;
        }
        
        if (commonLen > 0) {
            if (commonLen == child->fragment.length()) {
                collectWordsWithPrefix(child.get(), 
                                     builtPrefix + child->fragment,
                                     remainingPrefix.substr(commonLen),
                                     results);
            } else if (commonLen == remainingPrefix.length()) {
                collectWords(child.get(), builtPrefix + child->fragment, results);
            }
        }
    }
}

vector<string> CompressedBurstTrie::startsWith(const string& prefix) const {
    vector<string> results;
    if (prefix.empty()) return results;
    
    string processedPrefix = prefix;
    toLowerCase(processedPrefix);
    
    collectWordsWithPrefix(root.get(), "", processedPrefix, results);
    
    sort(results.begin(), results.end());
    if (results.size() > 10) {
        results.resize(10);
    }
    
    return results;
}