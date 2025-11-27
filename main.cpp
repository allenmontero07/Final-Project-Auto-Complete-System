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

// ---------------- SEARCH PREFIX ----------------
TrieNode* searchPrefix(TrieNode* root, const string &prefix) {
    TrieNode* node = root;
    for (char c : prefix) {
        if (!isalpha(c)) continue;
        c = tolower(c);
        int index = c - 'a';

        if (!node->children[index])
            return nullptr;
        node = node->children[index];
    }
    return node;
}

// ---------------- COLLECT WORDS ----------------
void collectWords(TrieNode* node, string currentWord, vector<WordEntry> &result) {
    if (node->isEndOfWord)
        result.push_back({currentWord, node->frequency});

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            char nextChar = 'a' + i;
            collectWords(node->children[i], currentWord + nextChar, result);
        }
    }
}

// ---------------- AUTOCOMPLETE ----------------
vector<string> autocomplete(TrieNode* root, const string &prefix) {
    vector<WordEntry> entries;
    vector<string> suggestions;

    TrieNode* node = searchPrefix(root, prefix);
    if (!node) return suggestions;

    // Use a normalized prefix for the collected word entries
    string normalizedPrefix = "";
    for (char c : prefix) {
        if (isalpha(c)) normalizedPrefix += tolower(c);
    }
    collectWords(node, normalizedPrefix, entries);

    // Sort by highest frequency
    sort(entries.begin(), entries.end(),
         [](const WordEntry &a, const WordEntry &b) {
             return a.frequency > b.frequency;
         });

    // Convert to simple string list
    for (auto &e : entries)
        suggestions.push_back(e.word);

    return suggestions;
}

// ---------------- DELETE WORD HELPER ----------------
bool deleteWordHelper(TrieNode* node, const string &word, int depth) {
    if (!node) return false;

    if (depth == word.size()) {
        if (!node->isEndOfWord) return false;
        node->isEndOfWord = false;
        node->frequency = 0; // Reset frequency

        for (int i = 0; i < 26; i++)
            if (node->children[i])
                return false; // Has children, cannot delete node

        return true; // Node can be deleted
    }

    int index = word[depth] - 'a';
    if (deleteWordHelper(node->children[index], word, depth + 1)) {
        delete node->children[index];
        node->children[index] = nullptr;

        // Check if current node can also be deleted
        if (!node->isEndOfWord) {
            for (int i = 0; i < 26; i++)
                if (node->children[i])
                    return false;
            return true;
        }
    }
    return false;
}

// ---------------- DELETE WORD ----------------
void deleteWord(TrieNode* root, const string &word) {
    string normalizedWord = "";
    for (char c : word) {
        if (isalpha(c)) normalizedWord += tolower(c);
    }
    deleteWordHelper(root, normalizedWord, 0);
}
// ---------------- PRINT ALL WORDS ----------------
void printAllWords(TrieNode* root) {
    vector<WordEntry> entries;
    collectWords(root, "", entries);

    cout << "\nWords in Trie:\n";
    if (entries.empty()) {
        cout << " (Trie is empty)\n";
    } else {
        for (auto &e : entries)
            cout << " - " << e.word << " (freq: " << e.frequency << ")\n";
    }
}

// ---------------- LOAD DICTIONARY ----------------
void loadDictionary(TrieNode* root, const string &filename) {
    ifstream file(filename);
    if (!file) {
        cout << "Could not open dictionary file '" << filename << "'.\n";
        return;
    }

    string word;
    while (file >> word)
        insertWord(root, word);

    cout << "Dictionary loaded successfully!\n";
}

// ---------------- LIVE SUGGEST MODE ----------------
void liveSuggest(TrieNode* root) {
    string prefix = "";
    char c;

    cout << "\nStart typing letter by letter (type '!' to exit live mode):\n";

    while (true) {
        cout << "Current prefix: " << prefix << " (Type next char or '!' to exit)\n> ";
        
        if (!(cin >> c)) {
             cout << "Input error or end of file.\n";
             break;
        }

        if (c == '!') break;
        if (!isalpha(c)) continue;

        prefix += tolower(c);

        vector<string> suggestions = autocomplete(root, prefix);

        cout << "\nSuggestions for \"" << prefix << "\":\n";
        if (suggestions.empty())
            cout << " (no suggestions)\n";
        else
            for (string s : suggestions) cout << " - " << s << endl;

        cout << endl;
    }
}// ---------------- MAIN MENU ----------------
int main() {
    TrieNode* root = new TrieNode();

    int choice;
    string word, filename;

    while (true) {
        cout << "\n========== TRIE AUTOCOMPLETE MENU ==========\n";
        cout << "1. Insert word\n";
        cout << "2. Delete word\n";
        cout << "3. Autocomplete (prefix search)\n";
        cout << "4. Print all words\n";
        cout << "5. Load dictionary from file\n";
        cout << "6. Real-time typing suggestions\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            // Handle invalid input (e.g., non-integer)
            cout << "Invalid input. Exiting.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break; 
        }

        switch (choice) {
            case 1:
                cout << "Enter word: ";
                cin >> word;
                insertWord(root, word);
                cout << "Inserted!\n";
                break;

            case 2:
                cout << "Enter word to delete: ";
                cin >> word;
                deleteWord(root, word);
                cout << "Deleted (if existed)!\n";
                break;

            case 3:
                cout << "Enter prefix: ";
                cin >> word;
                {
                    vector<string> suggestions = autocomplete(root, word);
                    if (suggestions.empty()) {
                        cout << "No suggestions found.\n";
                    } else {
                         for (string s : suggestions)
                             cout << " - " << s << endl;
                    }
                }
                break;

            case 4:
                printAllWords(root);
                break;

            case 5:
                cout << "Enter dictionary filename (e.g., dict.txt): ";
                cin >> filename;
                loadDictionary(root, filename);
                break;

            case 6:
                liveSuggest(root);
                break;

            case 7:
                // Exit and cleanup (delete root is a minimal cleanup)
                delete root;
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }
    return 0;
}