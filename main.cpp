#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <cctype> // for tolower, isalpha
#include <limits> // for numeric_limits
using namespace std;

// --- Core Data Structures ---

struct TrieNode {
    TrieNode* children[26];
    bool isEndOfWord;
    int frequency;  // Frequency counter

    TrieNode() {
        isEndOfWord = false;
        frequency = 0;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

// Word entry with frequency
struct WordEntry {
    string word;
    int frequency;
};

// ---------------- INSERT WORD ----------------
void insertWord(TrieNode* root, const string &word) {
    TrieNode* node = root;
    for (char c : word) {
        if (!isalpha(c)) continue;
        c = tolower(c);
        int index = c - 'a';

        if (!node->children[index])
            node->children[index] = new TrieNode();
        node = node->children[index];
    }
    node->isEndOfWord = true;
    node->frequency++;  // Increase frequency
}