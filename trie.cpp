// Trie (Prefix Tree) implementation in C++
// A trie is a tree used to store strings efficiently.
// Each node represents a character.
// A path from root to a node forms a word.
// Useful for dictionary lookup, autocomplete, prefix search, etc.

#include <iostream>
#include <string>
using namespace std;

class TrieNode {
public:
    TrieNode* children[26]; // 26 lowercase English letters
    bool isEndOfWord;       // true if this node marks the end of a word

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;

    // Helper function for deleting a word recursively.
    // It returns true if the current node should be deleted.
    bool remove(TrieNode* node, const string& word, int depth) {
        if (node == nullptr) {
            return false;
        }

        // If we reach the end of the word
        if (depth == word.length()) {
            // If the word is not present, do nothing
            if (!node->isEndOfWord) {
                return false;
            }

            node->isEndOfWord = false;

            // If node has no children, it can be removed
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != nullptr) {
                    return false; // still useful for another word
                }
            }

            return true; // safe to delete this node
        }

        int index = word[depth] - 'a';
        if (node->children[index] == nullptr) {
            return false;
        }

        bool shouldDeleteCurrent = remove(node->children[index], word, depth + 1);

        if (shouldDeleteCurrent) {
            delete node->children[index];
            node->children[index] = nullptr;
        }

        // If current node has no children and is not end of word,
        // it can also be deleted
        for (int i = 0; i < 26; i++) {
            if (node->children[i] != nullptr) {
                return false;
            }
        }

        return node->isEndOfWord == false;
    }

public:
    Trie() {
        root = new TrieNode();
    }

    // C = Create / Insert
    // Inserts a word into the trie.
    void insert(const string& word) {
        TrieNode* current = root;

        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }

        current->isEndOfWord = true;
    }

    // R = Read / Search
    // Returns true if the word exists in the trie.
    bool search(const string& word) const {
        TrieNode* current = root;

        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                return false;
            }
            current = current->children[index];
        }

        return current->isEndOfWord;
    }

    // Checks whether a prefix exists in the trie.
    bool startsWith(const string& prefix) const {
        TrieNode* current = root;

        for (char ch : prefix) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                return false;
            }
            current = current->children[index];
        }

        return true;
    }

    // D = Delete
    // Removes a word from the trie.
    void deleteWord(const string& word) {
        remove(root, word, 0);
    }
};

int main() {
    Trie trie;

    // Insert values
    trie.insert("cat");
    trie.insert("car");
    trie.insert("cart");
    trie.insert("dog");

    // Search words
    cout << "Search 'cat': " << trie.search("cat") << endl;
    cout << "Search 'car': " << trie.search("car") << endl;
    cout << "Search 'ca': " << trie.search("ca") << endl;

    // Prefix search
    cout << "Starts with 'ca': " << trie.startsWith("ca") << endl;
    cout << "Starts with 'do': " << trie.startsWith("do") << endl;

    // Delete a word
    trie.deleteWord("car");
    cout << "After deleting 'car': " << trie.search("car") << endl;

    return 0;
}