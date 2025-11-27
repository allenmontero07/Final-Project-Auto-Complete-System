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