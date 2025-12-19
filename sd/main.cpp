#include "headers.h"
#include "compressed_burst_trie.hpp"
#include <iostream>


using namespace std;

void loadDataFromFile(CompressedBurstTrie& trie, const string& filename) {
    ifstream file(filename);
    string line;
    
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }
    
    cout << "Loading data from " << filename << "..." << endl;
    int count = 0;
    
    auto start = chrono::high_resolution_clock::now();
    
    while (getline(file, line)) {
        if (!line.empty()) {
            trie.insert(line);
            count++;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    file.close();
    cout << "Successfully loaded " << count << " items into the trie." << endl;
    cout << "Total insertion time: " << duration.count() << " microseconds" << endl;
    cout << "Average insertion time per item: " << (count > 0 ? duration.count() / count : 0) << " microseconds" << endl;
    cout << "Time Complexity: O(n * m) where n = " << count << " words, m = average word length" << endl;
    cout << endl;
}

void displaySuggestions(const vector<string>& suggestions) {
    if (suggestions.empty()) {
        cout << "No suggestions found." << endl;
        return;
    }
    
    cout << "Top " << suggestions.size() << " suggestions:" << endl;
    for (size_t i = 0; i < suggestions.size(); ++i) {
        cout << i + 1 << ". " << suggestions[i] << endl;
    }
}

int main() {
    CompressedBurstTrie trie;
    
    loadDataFromFile(trie, "data.txt");
    
    cout << "=== Fast Autocomplete Search Engine ===" << endl;
    cout << "Commands:" << endl;
    cout << "  1. Type a prefix to get autocomplete suggestions" << endl;
    cout << "  2. 'search <word>' to search for exact word" << endl;
    cout << "  3. 'insert <word>' to insert a new word" << endl;
    cout << "  4. 'delete <word>' to delete a word" << endl;
    cout << "  5. 'quit' or 'exit' to exit\n" << endl;
    
    string input;
    while (true) {
        cout << "Enter command: ";
        getline(cin, input);
        
        if (input == "quit" || input == "exit") {
            break;
        }
        
        if (input.empty()) {
            continue;
        }
        
        if (input.compare(0, 7, "search ") == 0) {
            string word = input.substr(7);
            auto start = chrono::high_resolution_clock::now();
            bool found = trie.search(word);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "\n";
            if (found) {
                cout << "Word '" << word << "' found in trie!" << endl;
            } else {
                cout << "Word '" << word << "' not found in trie." << endl;
            }
            cout << "Search time: " << duration.count() << " microseconds" << endl;
            cout << "Time Complexity: O(m) where m = word length (" << word.length() << ")" << endl;
            cout << endl;
        }
        else if (input.compare(0, 7, "insert ") == 0) {
            string word = input.substr(7);
            auto start = chrono::high_resolution_clock::now();
            trie.insert(word);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "\n";
            cout << "Word '" << word << "' inserted successfully!" << endl;
            cout << "Insertion time: " << duration.count() << " microseconds" << endl;
            cout << "Time Complexity: O(m) where m = word length (" << word.length() << ")" << endl;
            cout << endl;
        }
        else if (input.compare(0, 7, "delete ") == 0) {
            string word = input.substr(7);
            auto start = chrono::high_resolution_clock::now();
            bool deleted = trie.remove(word);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "\n";
            if (deleted) {
                cout << "Word '" << word << "' deleted successfully!" << endl;
            } else {
                cout << "Word '" << word << "' not found in trie." << endl;
            }
            cout << "Deletion time: " << duration.count() << " microseconds" << endl;
            cout << "Time Complexity: O(m) where m = word length (" << word.length() << ")" << endl;
            cout << endl;
        }
        else {
            auto start = chrono::high_resolution_clock::now();
            auto suggestions = trie.startsWith(input);
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            
            cout << "\n";
            displaySuggestions(suggestions);
            cout << "Autocomplete time: " << duration.count() << " microseconds" << endl;
            cout << "Time Complexity: O(m + k) where m = prefix length (" << input.length() 
                      << "), k = results (" << suggestions.size() << ")" << endl;
            cout << endl;
        }
    }
    
    cout << "Thank you for using the Autocomplete Search Engine!" << endl;
    return 0;
}