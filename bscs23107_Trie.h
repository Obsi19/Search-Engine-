#pragma once
#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include "WordInDocument.h" // Include WordInDocument header

using namespace std;

// Trie Node Class
class TrieNode {
public:
    unordered_map<char, TrieNode*> children; // Child nodes
    vector<WordInDocument> wordData;        // Data for words in documents
    bool isEndOfWord;                       // Marks the end of a word

    TrieNode() : isEndOfWord(false) {}
};

// Trie Class
class Trie {
private:
    TrieNode* root;

public:
    Trie() : root(new TrieNode()) {}

    // Insert a word into the Trie
    void insert(const string& word, const string& documentName, int position) {
        helperInsert(root, word, 0, documentName, position);
    }

	// Get the root of the Trie
	TrieNode* getRoot() {
		return root;
	}

    // Search for a word in the Trie
    TrieNode* search(const string& word) {
        return helperSearch(root, word, 0);
    }

    // Get documents where the word appears
    vector<string> getDocuments(const string& word) {
        TrieNode* node = search(word);
        vector<string> documents;

        if (node) {
            for (const auto& wd : node->wordData) {
                documents.push_back(wd.documentName);
            }
        }
        return documents;
    }

    // Get positions of the word in a specific document
    vector<int> getPositions(const string& word, const string& documentName) {
        TrieNode* node = search(word);
        if (!node) return {};

        for (const auto& wd : node->wordData) {
            if (wd.documentName == documentName) {
                return wd.position;
            }
        }
        return {};
    }

    // Dump the Trie to a file
    void dumpTrie(const string& filePath) {
        ofstream file(filePath, ios::out);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file for dumping: " << filePath << "\n";
            return;
        }
        dumpTrieHelper(root, "", file);
        file.close();
    }

    // Load the Trie from a file
    void loadTrie(const string& filePath) {
        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file for loading: " << filePath << "\n";
            return;
        }
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string word, docName;
            int pos;
            ss >> word;
            while (ss >> docName >> pos) {
                insert(word, docName, pos);
            }
        }
        file.close();
    }

    // Free memory
    ~Trie() {
        clear(root);
    }

private:
    // Helper function for insertion
    void helperInsert(TrieNode* node, const string& word, int index, const string& documentName, int position) {
        if (index == word.size()) {
            node->isEndOfWord = true;

            // Check if the document is already in wordData
            auto it = find_if(node->wordData.begin(), node->wordData.end(),
                [&documentName](const WordInDocument& wd) {
                    return wd.documentName == documentName;
                });

            if (it != node->wordData.end()) {
                // Document exists, add position
                it->addPosition(position);
            }
            else {
                // Document doesn't exist, create a new entry
                node->wordData.emplace_back(documentName, position);
            }
            return;
        }

        char c = word[index];
        if (!node->children[c]) {
            node->children[c] = new TrieNode();
        }
        helperInsert(node->children[c], word, index + 1, documentName, position);
    }

    // Helper function for searching
    TrieNode* helperSearch(TrieNode* node, const string& word, int index) {
        if (index == word.size()) {
            return node->isEndOfWord ? node : nullptr;
        }

        char c = word[index];
        if (!node->children[c]) {
            return nullptr;
        }
        return helperSearch(node->children[c], word, index + 1);
    }

    // Helper function for dumping Trie
    void dumpTrieHelper(TrieNode* node, string currentWord, ofstream& file) {
        if (node->isEndOfWord) {
            file << currentWord;
            for (const auto& wd : node->wordData) {
                for (int pos : wd.position) {
                    file << " " << wd.documentName << " " << pos;
                }
            }
            file << "\n";
        }
        for (auto& childPair : node->children) {
            char c = childPair.first;
            TrieNode* child = childPair.second;
            dumpTrieHelper(child, currentWord + c, file);
        }
    }

    // Helper function for memory cleanup
    void clear(TrieNode* node) {
        for (auto& childPair : node->children) {
            clear(childPair.second);
        }
        delete node;
    }
};
