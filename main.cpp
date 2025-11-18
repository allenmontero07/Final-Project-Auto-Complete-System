#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct TrieNode {
    TrieNode* children[26]; // For lowercase letters 'a' to 'z'
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};


void insertWord(TrieNode* root, const string &word) {
    TrieNode* node = root;
    for (char c : word) {
        int index = c - 'a';
        if (!node->children[index])
            node->children[index] = new TrieNode();
        node = node->children[index];
    }
    node->isEndOfWord = true;
}

TrieNode* searchPrefix(TrieNode* root, const string &prefix) {
    TrieNode* node = root;
    for (char c : prefix) {
        int index = c - 'a';
        if (!node->children[index])
            return nullptr; // Prefix not found
        node = node->children[index];
    }
    return node;
}

void collectWords(TrieNode* node, string currentWord, vector<string> &result) {
    if (node->isEndOfWord)
        result.push_back(currentWord);

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            char nextChar = 'a' + i;
            collectWords(node->children[i], currentWord + nextChar, result);
        }
    }
}

vector<string> autocomplete(TrieNode* root, const string &prefix) {
    vector<string> suggestions;
    TrieNode* node = searchPrefix(root, prefix);
    if (node) {
        collectWords(node, prefix, suggestions);
    }
    return suggestions;
}

int main() {
    TrieNode* root = new TrieNode();

    // Insert words into the Trie
    insertWord(root, "apple");
    insertWord(root, "app");
    insertWord(root, "application");
    insertWord(root, "bat");
    insertWord(root, "ball");
    insertWord(root, "banana");

    // Autocomplete for prefix "app"
    vector<string> suggestions = autocomplete(root, "app");

    cout << "Suggestions for 'app':\n";
    for (const string &word : suggestions)
        cout << word << endl;

    return 0;
}

