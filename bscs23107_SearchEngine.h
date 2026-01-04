#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <set>
#include <queue>
#include <numeric> 
#include <vector>
#include <filesystem>
#include <algorithm> 
#include "WordInDocument.h"
#include "Trie.h"
#include <map>

using namespace std;

//extra helper function to sort the documents by frequency and 5 words before and after;
// Helper function to extract 5 words before and after a position
vector<string> extractContext(const vector<string>& words, int pos, int windowSize = 5) {
    vector<string> context;

    int start = max(0, pos - windowSize); 
    int end = min((int)words.size(), pos + windowSize + 1);
    for (int i = start; i < end; ++i) {
        context.push_back(words[i]);
    }

    return context;
}

vector<pair<string, int>> rankDocuments(const vector<WordInDocument>& docList, const string& query) {
    vector<pair<string, int>> rankedDocs;
    for (const auto& doc : docList) {
        rankedDocs.emplace_back(doc.documentName, doc.position.size());
    }
    sort(rankedDocs.begin(), rankedDocs.end(), [](const auto& a, const auto& b) {
        return a.second > b.second; 
        });
    return rankedDocs;
}


class SearchEngine
{
private:
    unordered_map<string, vector<WordInDocument>> hashmap;

    void ConstructHashIndex(const string& path, const string& docname, unordered_map<string, vector<WordInDocument>>& hashmap); // parse fucntion 
	Trie trie;

public:

	// hashmaps implementation
	void crawlDoc(string& FolderPath);  // crawl function
	void DumpSearchEngine(const string& path); // dump function
	void printSearchEngine(SearchEngine& searchEngine); // print function
	void loadSearchEngine(const string& filePath); // Load function
	void Search_hashmap_1word(SearchEngine& engine, const std::string& query); // search function for loaded engine (a)
	void Search_hashmap_twoWords(SearchEngine& engine, const string& word1, const string& word2); // search function for loaded engine (b)
	void Search_hashmap_multipleWords(SearchEngine& engine, const vector<string>& words); // search function for loaded engine (c)
    void Search_sentence(SearchEngine& engine, const string& query); // search function for loaded engine (d)
	void Search_subtract(SearchEngine& engine, const string& word1, const string& word2); // search function for loaded engine (e)

    //////////////////////////////////////////////////////////////////////////////////////////////////

    // trie implementation
    void ConstructTrieIndex(const string& filePath, const string& docName);
    void crawlDoc_trie(const string& folderPath);
    void printTrieContents();
    void printTrieHelper(TrieNode* node, const string& currentWord);
    void DumpSearchEngine_trie(const string& path);
    void dumpTrieHelper(TrieNode* node, const string& currentWord, ofstream& file);
	void loadSearchEngine_trie(const string& filePath);
    void Search_trie_1word(const string& query);
    void Search_trie_twoWords(const string& word1, const string& word2);
	void Search_trie_multipleWords(const vector<string>& words);
    void Search_trie_sentence(const string& sentence);
	void Search_trie_subtract(const string& word1, const string& word2);










};


void SearchEngine::ConstructHashIndex(const string& filePath, const string& docName,
    unordered_map<string, vector<WordInDocument>>& hashMap) {
    ifstream file(filePath);
    if (!file.is_open()) {
        throw runtime_error("Error: Unable to open file " + filePath);
    }

    string line;
    int position = 0;

    while (getline(file, line)) {
        istringstream stream(line);
        string word;

        while (stream >> word) {
            position++;

            // Basic cleanup
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());

            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });

            // Efficiently update hashMap
            auto& docList = hashMap[word];
            auto it = find_if(docList.begin(), docList.end(),
                [&docName](const WordInDocument& doc) { return doc.documentName == docName; });

            if (it != docList.end()) {
                it->addPosition(position);
            }
            else {
                docList.emplace_back(docName, position);
            }
        }
    }

    file.close();
}

void SearchEngine::crawlDoc(string& folderPath) {   
    time_t start, end;
    time(&start);

    int fileCounter = 1; 
    for (int i = 0; i < 1000; i++) {
        ostringstream fileNameStream;
        fileNameStream << folderPath << "/review_" << fileCounter << ".txt"; 
        string filePath = fileNameStream.str();

        ifstream file(filePath);
        if (!file.is_open()) {
            cerr << "No more files found after: " << filePath << "\n";
            break;
        }

       cout << "Processing file: " << filePath << "\n";
        ConstructHashIndex(filePath, "review_" + to_string(fileCounter),hashmap);
        fileCounter++;
    }

    time(&end);
	cout << "Crawling completed in " << difftime(end, start) << " seconds.\n";
}

void SearchEngine::DumpSearchEngine(const string& path) {
	ofstream file(path);
	if (!file.is_open()) {
		cerr << "Error: Unable to open file " << path << endl;
		return;
	}
    for (const auto& pair : hashmap) {
        const string& word = pair.first;           
        const auto& docList = pair.second;        

        file << word; 
        for (const auto& doc : docList) {
            file << " | " << doc.documentName;
            for (const auto& pos : doc.position) {
                file << " " << pos; 
            }
        }
        file << " \n"; 
    }

    file.close();
	
}

void SearchEngine::printSearchEngine(SearchEngine& searchEngine) {
	for (auto& word : searchEngine.hashmap) {
		cout << word.first << " ";
		for (auto& doc : word.second) {
			cout << doc.documentName << " ";
			for (auto& pos : doc.position) {
				cout << pos << " ";
			}
            cout << "(Count: " << doc.position.size() << ") ";
		}
		cout << "\n";
	}
}

void SearchEngine::loadSearchEngine(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return;
    }

    hashmap.clear(); 

    string line;
    while (getline(file, line)) {
        istringstream stream(line);

        string word;
        if (!(stream >> word)) {
            cerr << "Error: Malformed line in file: " << line << endl;
            continue;
        }

        vector<WordInDocument> docList;
        string segment;
        while (getline(stream, segment, '|')) { // Split by '|'.
            istringstream docStream(segment);
            string docName;
            if (!(docStream >> docName)) continue;

            WordInDocument doc(docName);
            int position;
            while (docStream >> position) {
                doc.addPosition(position);
            }
            docList.push_back(doc);
        }

        hashmap[word] = docList;
    }

    file.close();
}

void SearchEngine::Search_hashmap_1word(SearchEngine& engine, const string& query) {
    auto it = engine.hashmap.find(query); // Search for the word in hashmap
    if (it == engine.hashmap.end()) {
        cout << "Word \"" << query << "\" not found in the search engine.\n";
        return;
    }

    const auto& docList = it->second; // Retrieve the list of documents containing the word
    cout << "Word \"" << query << "\" found in " << docList.size() << " documents.\n";

    // Rank documents by the number of occurrences
    vector<pair<string, int>> rankedDocs = rankDocuments(docList, query);

    string FolderPath = "review_text"; // Adjust folder path as needed

    // Iterate over the ranked documents
    for (const auto& docPair : rankedDocs) {
        const string& docName = docPair.first;
        int count = docPair.second;

        cout << "Document: " << docName << " (Occurrences: " << count << ")\n";

        // Construct the file path for the document
        string filePath = FolderPath + "/" + docName + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        // Read the file content into a vector of words
        vector<string> words;
        string word;
        while (file >> word) {
            // Clean and normalize the word (remove punctuation and convert to lowercase)
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            words.push_back(word);
        }
        file.close();

        // Extract and print context for each occurrence of the word
        for (const auto& doc : docList) {
            if (doc.documentName == docName) { // Match document name for context extraction
                for (const auto& pos : doc.position) {
                    vector<string> context = extractContext(words, pos - 1); // Adjust for 0-based indexing
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
    }
}

void SearchEngine::Search_hashmap_twoWords(SearchEngine& engine, const string& word1, const string& word2) {
    auto it1 = engine.hashmap.find(word1);
    auto it2 = engine.hashmap.find(word2);

    // Check if at least one word exists in the hashmap
    if (it1 == engine.hashmap.end() && it2 == engine.hashmap.end()) {
        cout << "Neither \"" << word1 << "\" nor \"" << word2 << "\" found in the search engine.\n";
        return;
    }

    map<string, pair<int, int>> docOccurrences; // Map to store occurrences of both words in documents

    // Process documents for word1
    if (it1 != engine.hashmap.end()) {
        const auto& docList1 = it1->second;
        for (const auto& doc : docList1) {
            docOccurrences[doc.documentName].first += doc.position.size(); // Count occurrences of word1
        }
    }

    // Process documents for word2
    if (it2 != engine.hashmap.end()) {
        const auto& docList2 = it2->second;
        for (const auto& doc : docList2) {
            docOccurrences[doc.documentName].second += doc.position.size(); // Count occurrences of word2
        }
    }

    // Rank documents
    vector<pair<string, pair<int, int>>> rankedDocs(docOccurrences.begin(), docOccurrences.end());
    sort(rankedDocs.begin(), rankedDocs.end(),
        [](const pair<string, pair<int, int>>& a, const pair<string, pair<int, int>>& b) {
            int aTotal = a.second.first + a.second.second;
            int bTotal = b.second.first + b.second.second;
            if ((a.second.first > 0 && a.second.second > 0) != (b.second.first > 0 && b.second.second > 0)) {
                return (a.second.first > 0 && a.second.second > 0) > (b.second.first > 0 && b.second.second > 0);
            }
            return aTotal > bTotal;
        });

    cout << "Documents containing \"" << word1 << "\" or \"" << word2 << "\":\n";

    string FolderPath = "review_text"; // Adjust folder path as needed

    // Iterate over the ranked documents
    for (const auto& docPair : rankedDocs) {
        const string& docName = docPair.first;
        int word1Count = docPair.second.first;
        int word2Count = docPair.second.second;
        int totalOccurrences = word1Count + word2Count;

        cout << "Document: " << docName << " (Occurrences: " << totalOccurrences
            << ", \"" << word1 << "\": " << word1Count
            << ", \"" << word2 << "\": " << word2Count << ")\n";

        // Construct the file path for the document
        string filePath = FolderPath + "/" + docName + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        // Read the file content into a vector of words
        vector<string> words;
        string word;
        while (file >> word) {
            // Clean and normalize the word (remove punctuation and convert to lowercase)
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            words.push_back(word);
        }
        file.close();

        // Extract and print context for each occurrence of word1 and word2
        for (const auto& doc : (it1 != engine.hashmap.end() ? it1->second : vector<WordInDocument>())) {
            if (doc.documentName == docName) { // Match document name for context extraction
                for (const auto& pos : doc.position) {
                    vector<string> context = extractContext(words, pos - 1); // Adjust for 0-based indexing
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }

        for (const auto& doc : (it2 != engine.hashmap.end() ? it2->second : vector<WordInDocument>())) {
            if (doc.documentName == docName) { // Match document name for context extraction
                for (const auto& pos : doc.position) {
                    vector<string> context = extractContext(words, pos - 1); // Adjust for 0-based indexing
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
    }
}

void SearchEngine::Search_hashmap_multipleWords(SearchEngine& engine, const vector<string>& words) {
    if (words.empty()) {
        cout << "No words provided for search.\n";
        return;
    }

    map<string, vector<int>> docOccurrences; // Map to store occurrences of each word in documents

    // Process each word in the query
    for (const auto& word : words) {
        auto it = engine.hashmap.find(word);
        if (it == engine.hashmap.end()) continue;

        const auto& docList = it->second;
        for (const auto& doc : docList) {
            docOccurrences[doc.documentName].resize(words.size(), 0);
            docOccurrences[doc.documentName][&word - &words[0]] += doc.position.size(); // Store count for this word
        }
    }

    // Rank documents
    vector<pair<string, vector<int>>> rankedDocs(docOccurrences.begin(), docOccurrences.end());
    sort(rankedDocs.begin(), rankedDocs.end(),
        [&words](const pair<string, vector<int>>& a, const pair<string, vector<int>>& b) {
            // Prioritize documents containing all words
            bool aContainsAll = all_of(a.second.begin(), a.second.end(), [](int count) { return count > 0; });
            bool bContainsAll = all_of(b.second.begin(), b.second.end(), [](int count) { return count > 0; });
            if (aContainsAll != bContainsAll) {
                return aContainsAll > bContainsAll;
            }

            // Sort by total occurrences
            int aTotal = accumulate(a.second.begin(), a.second.end(), 0);
            int bTotal = accumulate(b.second.begin(), b.second.end(), 0);
            return aTotal > bTotal;
        });

    cout << "Documents containing any of the words:";
    for (const auto& word : words) {
        cout << " \"" << word << "\"";
    }
    cout << ":\n";

    string FolderPath = "review_text"; // Adjust folder path as needed

    // Iterate over the ranked documents
    for (const auto& docPair : rankedDocs) {
        const string& docName = docPair.first;
        const vector<int>& counts = docPair.second;

        cout << "Document: " << docName << " (Total Occurrences: " << accumulate(counts.begin(), counts.end(), 0) << ")\n";
        for (size_t i = 0; i < words.size(); ++i) {
            cout << "  \"" << words[i] << "\": " << counts[i] << "\n";
        }

        // Construct the file path for the document
        string filePath = FolderPath + "/" + docName + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        // Read the file content into a vector of words
        vector<string> docWords;
        string word;
        while (file >> word) {
            // Clean and normalize the word (remove punctuation and convert to lowercase)
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            docWords.push_back(word);
        }
        file.close();

        // Extract and print context for each word
        for (size_t i = 0; i < words.size(); ++i) {
            const auto& searchWord = words[i];
            auto it = engine.hashmap.find(searchWord);
            if (it == engine.hashmap.end()) continue;

            const auto& docList = it->second;
            for (const auto& doc : docList) {
                if (doc.documentName == docName) { // Match document name for context extraction
                    for (const auto& pos : doc.position) {
                        vector<string> context = extractContext(docWords, pos - 1); // Adjust for 0-based indexing
                        cout << "...";
                        for (const auto& ctxWord : context) {
                            cout << ctxWord << " ";
                        }
                        cout << "...\n";
                    }
                }
            }
        }
    }
}

void SearchEngine::Search_sentence(SearchEngine& engine, const string& query) {
    // Check if the query is a sentence (starts and ends with ")
    if (query.front() != '"' || query.back() != '"') {
        cout << "Invalid sentence query. Make sure the query starts and ends with quotation marks.\n";
        return;
    }

    // Extract the sentence and tokenize it
    string sentence = query.substr(1, query.size() - 2); // Remove surrounding quotes
    istringstream stream(sentence);
    vector<string> sentenceWords;
    string word; // Declare as mutable
    while (stream >> word) {
        // Clean and normalize each word
        word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
        sentenceWords.push_back(word);
    }

    if (sentenceWords.empty()) {
        cout << "The sentence contains no searchable words.\n";
        return;
    }

    map<string, vector<int>> sentenceOccurrences; // Map to store sentence occurrences and positions per document
    string folderPath = "review_text";            // Adjust the folder path as needed

    // Iterate over the hashmap to process all documents
    for (const auto& pair : engine.hashmap) {
        const string& wordKey = pair.first;                   // Access the key (word)
        const vector<WordInDocument>& docList = pair.second; // Access the value (docList)

        for (const auto& doc : docList) {
            const string& docName = doc.documentName;

            // Open the document to scan its content
            string filePath = folderPath + "/" + docName + ".txt";
            ifstream file(filePath, ios::in);
            if (!file.is_open()) {
                cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
                continue;
            }

            // Read the document into a vector of words
            vector<string> words;
            string docWord; // Declare as mutable for reading from file
            while (file >> docWord) {
                docWord.erase(remove_if(docWord.begin(), docWord.end(),
                    [](unsigned char c) { return ispunct(c); }),
                    docWord.end());
                transform(docWord.begin(), docWord.end(), docWord.begin(),
                    [](unsigned char c) { return tolower(c); });
                words.push_back(docWord);
            }
            file.close();

            // Check for sentence occurrences
            vector<int> positions; // Store positions of occurrences
            for (size_t i = 0; i + sentenceWords.size() <= words.size(); ++i) {
                if (equal(sentenceWords.begin(), sentenceWords.end(), words.begin() + i)) {
                    positions.push_back(i); // Store starting position of the match
                }
            }

            if (!positions.empty()) {
                sentenceOccurrences[docName] = positions;
            }
        }
    }

    // Sort documents by the number of occurrences
    vector<pair<string, vector<int>>> rankedDocs(sentenceOccurrences.begin(), sentenceOccurrences.end());
    sort(rankedDocs.begin(), rankedDocs.end(),
        [](const auto& a, const auto& b) { return a.second.size() > b.second.size(); });

    // Output results
    cout << "Documents containing the sentence \"" << sentence << "\":\n";
    for (const auto& doc : rankedDocs) {
        const string& docName = doc.first;
        const vector<int>& positions = doc.second;
        cout << "Document: " << docName << " (Occurrences: " << positions.size() << ")\n";

        // Open the document again to extract and display context
        string filePath = folderPath + "/" + docName + ".txt";
        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        // Read the document into a vector of words
        vector<string> words;
        string docWord; // Declare as mutable for reading from file
        while (file >> docWord) {
            docWord.erase(remove_if(docWord.begin(), docWord.end(), [](unsigned char c) { return ispunct(c); }), docWord.end());
            transform(docWord.begin(), docWord.end(), docWord.begin(), [](unsigned char c) { return tolower(c); });
            words.push_back(docWord);
        }
        file.close();

        // Extract and print context for each occurrence of the sentence
        for (int pos : positions) {
            vector<string> context = extractContext(words, pos, 5); // Extract 5 words before and after
            cout << "...";
            for (const string& ctxWord : context) {
                cout << ctxWord << " ";
            }
            cout << "...\n";
        }
    }
}

void SearchEngine::Search_subtract(SearchEngine& engine, const string& word1, const string& word2) {
    if (word1.empty() || word2.empty()) {
        cout << "Both words must be non-empty.\n";
        return;
    }

    // Find documents containing word1
    auto it1 = engine.hashmap.find(word1);
    if (it1 == engine.hashmap.end()) {
        cout << "Word \"" << word1 << "\" not found in the search engine.\n";
        return;
    }

    // Find documents containing word2
    auto it2 = engine.hashmap.find(word2);

    // Retrieve document lists for both words
    const auto& docList1 = it1->second;
    vector<string> docsWithWord1;
    vector<string> docsWithWord2; // Use vector instead of unordered_set

    // Add documents containing word1 to a list
    for (const auto& doc : docList1) {
        docsWithWord1.push_back(doc.documentName);
    }

    // Add documents containing word2 to a vector (if it exists)
    if (it2 != engine.hashmap.end()) {
        const auto& docList2 = it2->second;
        for (const auto& doc : docList2) {
            docsWithWord2.push_back(doc.documentName);
        }
    }

    // Filter documents: Keep only those with word1 but not word2
    vector<string> resultDocs;
    unordered_map<string, vector<int>> word1Positions; // To store positions of word1 for context

    for (const auto& doc : docList1) {
        // Check if the document with word1 is not in the documents with word2
        bool found = false;
        for (const auto& docWithWord2 : docsWithWord2) {
            if (doc.documentName == docWithWord2) {
                found = true;
                break;
            }
        }

        if (!found) {
            resultDocs.push_back(doc.documentName);

            // Now, store the positions of word1 in this document
            string filePath = "review_text/" + doc.documentName + ".txt";
            ifstream file(filePath, ios::in);
            if (!file.is_open()) {
                cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
                continue;
            }

            vector<string> words;
            string docWord;
            while (file >> docWord) {
                docWord.erase(remove_if(docWord.begin(), docWord.end(), [](unsigned char c) { return ispunct(c); }), docWord.end());
                transform(docWord.begin(), docWord.end(), docWord.begin(), [](unsigned char c) { return tolower(c); });
                words.push_back(docWord);
            }
            file.close();

            // Search for occurrences of word1 in the document
            vector<int> positions;
            for (size_t i = 0; i < words.size(); ++i) {
                if (words[i] == word1) {
                    positions.push_back(i); // Store position of word1
                }
            }

            if (!positions.empty()) {
                word1Positions[doc.documentName] = positions; // Store positions for this document
            }
        }
    }

    // Output results
    cout << "Documents containing \"" << word1 << "\" but not \"" << word2 << "\":\n";
    if (resultDocs.empty()) {
        cout << "No documents found.\n";
        return;
    }

    for (const auto& docName : resultDocs) {
        cout << "Document: " << docName << " (Occurrences of \"" << word1 << "\": " << word1Positions[docName].size() << ")\n";

        // Open the document to extract and print context for each occurrence of word1
        string filePath = "review_text/" + docName + ".txt";
        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        vector<string> words;
        string docWord;
        while (file >> docWord) {
            docWord.erase(remove_if(docWord.begin(), docWord.end(), [](unsigned char c) { return ispunct(c); }), docWord.end());
            transform(docWord.begin(), docWord.end(), docWord.begin(), [](unsigned char c) { return tolower(c); });
            words.push_back(docWord);
        }
        file.close();

        // Extract and print context for each occurrence of word1
        const auto& positions = word1Positions[docName];
        for (int pos : positions) {
            vector<string> context = extractContext(words, pos - 1, 5); // Extract 5 words before and after
            cout << "...";
            for (const string& ctxWord : context) {
                cout << ctxWord << " ";
            }
            cout << "...\n";
        }
    }
}



//////////////////////////////////////////////////////////////////////////////////////////////////

void SearchEngine::ConstructTrieIndex(const string& filePath, const string& docName) {
    ifstream file(filePath);
    if (!file.is_open()) {
        throw runtime_error("Error: Unable to open file " + filePath);
    }

    string line;
    int position = 0;

    while (getline(file, line)) {
        istringstream stream(line);
        string word;

        while (stream >> word) {
            position++;

            // Basic cleanup: remove punctuation and convert to lowercase
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });

            // Insert word into the Trie
            trie.insert(word, docName, position);
        }
    }

    file.close();
}

void SearchEngine::crawlDoc_trie(const string& folderPath) {
    time_t start, end;
    time(&start);

    int fileCounter = 1;

    for (int i = 0; i < 1000; i++) {
        // Construct the file path for each review file
        ostringstream fileNameStream;
        fileNameStream << folderPath << "/review_" << fileCounter << ".txt";
        string filePath = fileNameStream.str();

        // Attempt to open the file
        ifstream file(filePath);
        if (!file.is_open()) {
            cerr << "No more files found after: " << filePath << "\n";
            break;
        }

        cout << "Processing file: " << filePath << "\n";

        // Index the document's content into the Trie
        ConstructTrieIndex(filePath, "review_" + to_string(fileCounter));

        fileCounter++;
    }

    time(&end);
    cout << "Crawling completed in " << difftime(end, start) << " seconds.\n";
}

void SearchEngine::printTrieContents() {
    TrieNode* root = trie.getRoot();
    if (!root) {
        cout << "Trie is empty." << endl;
        return;
    }
    printTrieHelper(root, "");
}

void SearchEngine::printTrieHelper(TrieNode* node, const string& currentWord) {
    if (node->isEndOfWord) {
        cout << "Word: " << currentWord << endl;
        for (const auto& wordData : node->wordData) {
            cout << "  Document: " << wordData.documentName << " Positions: ";
            for (const int& pos : wordData.position) {
                cout << pos << " ";
            }
            cout << endl;
        }
    }
    for (const auto& child : node->children) {
        printTrieHelper(child.second, currentWord + child.first);
    }
}

void SearchEngine::DumpSearchEngine_trie(const string& path) {
    ofstream file(path);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << path << endl;
        return;
    }

    // Recursively write the Trie to the file
    dumpTrieHelper(trie.getRoot(), "", file);
    file.close();
}

void SearchEngine::dumpTrieHelper(TrieNode* node, const string& currentWord, ofstream& file) {
    if (node->isEndOfWord) {
        file << currentWord;
        for (const auto& wordDoc : node->wordData) {
            file << " | " << wordDoc.documentName;
            for (int pos : wordDoc.position) {
                file << " " << pos;
            }
        }
        file << "\n";
    }

    for (const auto& childPair : node->children) {
        char c = childPair.first;
        TrieNode* child = childPair.second;
        dumpTrieHelper(child, currentWord + c, file);
    }
}

void SearchEngine::loadSearchEngine_trie(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filePath << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        istringstream stream(line);

        string word;
        if (!(stream >> word)) {
            cerr << "Error: Malformed line in file: " << line << endl;
            continue;
        }

        string segment;
        while (getline(stream, segment, '|')) {
            istringstream docStream(segment);
            string docName;
            if (!(docStream >> docName)) continue;

            int position;
            while (docStream >> position) {
                trie.insert(word, docName, position);
            }
        }
    }

    file.close();
}

void SearchEngine::Search_trie_1word(const string& query) {
    TrieNode* node = trie.search(query);
    if (!node || !node->isEndOfWord) {
        cout << "Word \"" << query << "\" not found in the trie." << endl;
        return;
    }

    const auto& wordData = node->wordData;
    cout << "Word \"" << query << "\" found in " << wordData.size() << " documents." << endl;

    // Sort documents by the number of occurrences
    vector<pair<string, int>> rankedDocs;
    for (const auto& doc : wordData) {
        rankedDocs.emplace_back(doc.documentName, doc.position.size());
    }
    sort(rankedDocs.begin(), rankedDocs.end(), [](const auto& a, const auto& b) {
        return a.second > b.second; 
        });

    string folderPath = "review_text"; // Adjust folder path as needed

    for (const auto& docPair : rankedDocs) {
        const string& docName = docPair.first;
        int count = docPair.second;

        cout << "Document: " << docName << " (Occurrences: " << count << ")\n";

        string filePath = folderPath + "/" + docName + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        vector<string> words;
        string word;
        while (file >> word) {
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            words.push_back(word);
        }
        file.close();

        for (const auto& doc : wordData) {
            if (doc.documentName == docName) { 
                for (const int& pos : doc.position) {
                    vector<string> context = extractContext(words, pos - 1); // Adjust for 0-based indexing
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
    }
}

void SearchEngine::Search_trie_twoWords(const string& word1, const string& word2) {
    TrieNode* node1 = trie.search(word1);
    TrieNode* node2 = trie.search(word2);

    if ((!node1 || !node1->isEndOfWord) && (!node2 || !node2->isEndOfWord)) {
        cout << "Neither \"" << word1 << "\" nor \"" << word2 << "\" found in the trie." << endl;
        return;
    }

    vector<pair<string, pair<int, int>>> docOccurrences;

    if (node1 && node1->isEndOfWord) {
        for (const auto& doc : node1->wordData) {
            bool found = false;
            for (auto& entry : docOccurrences) {
                if (entry.first == doc.documentName) {
                    entry.second.first += doc.position.size();
                    found = true;
                    break;
                }
            }
            if (!found) {
                docOccurrences.emplace_back(doc.documentName, make_pair(doc.position.size(), 0));
            }
        }
    }

    if (node2 && node2->isEndOfWord) {
        for (const auto& doc : node2->wordData) {
            bool found = false;
            for (auto& entry : docOccurrences) {
                if (entry.first == doc.documentName) {
                    entry.second.second += doc.position.size();
                    found = true;
                    break;
                }
            }
            if (!found) {
                docOccurrences.emplace_back(doc.documentName, make_pair(0, doc.position.size()));
            }
        }
    }

    sort(docOccurrences.begin(), docOccurrences.end(), [](const auto& a, const auto& b) {
        int aTotal = a.second.first + a.second.second;
        int bTotal = b.second.first + b.second.second;
        if ((a.second.first > 0 && a.second.second > 0) != (b.second.first > 0 && b.second.second > 0)) {
            return (a.second.first > 0 && a.second.second > 0) > (b.second.first > 0 && b.second.second > 0);
        }
        return aTotal > bTotal;
        });

    string folderPath = "review_text"; // Adjust folder path as needed
    for (const auto& doc : docOccurrences) {
        cout << "Document: " << doc.first << " (Occurrences: " << doc.second.first + doc.second.second << ")\n";
        cout << "  \"" << word1 << "\": " << doc.second.first << " \"" << word2 << "\": " << doc.second.second << "\n";

        // Construct the file path for the document
        string filePath = folderPath + "/" + doc.first + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        vector<string> words;
        string word;
        while (file >> word) {
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            words.push_back(word);
        }
        file.close();

        // Extract and print context for each occurrence of both words
        for (const auto& docNode : node1->wordData) {
            if (docNode.documentName == doc.first) {
                for (const int& pos : docNode.position) {
                    vector<string> context = extractContext(words, pos - 1);
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
        for (const auto& docNode : node2->wordData) {
            if (docNode.documentName == doc.first) {
                for (const int& pos : docNode.position) {
                    vector<string> context = extractContext(words, pos - 1);
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
    }
}

void SearchEngine::Search_trie_multipleWords(const vector<string>& words) {
    if (words.empty()) {
        cout << "No words provided for search." << endl;
        return;
    }

    vector<pair<string, vector<int>>> docOccurrences;

    for (const auto& word : words) {
        TrieNode* node = trie.search(word);
        if (!node || !node->isEndOfWord) continue;

        for (const auto& doc : node->wordData) {
            bool found = false;
            for (auto& entry : docOccurrences) {
                if (entry.first == doc.documentName) {
                    entry.second.push_back(doc.position.size());
                    found = true;
                    break;
                }
            }
            if (!found) {
                vector<int> counts(words.size(), 0);
                counts[&word - &words[0]] = doc.position.size();
                docOccurrences.emplace_back(doc.documentName, counts);
            }
        }
    }

    sort(docOccurrences.begin(), docOccurrences.end(), [&words](const auto& a, const auto& b) {
        bool aContainsAll = all_of(a.second.begin(), a.second.end(), [](int count) { return count > 0; });
        bool bContainsAll = all_of(b.second.begin(), b.second.end(), [](int count) { return count > 0; });
        if (aContainsAll != bContainsAll) {
            return aContainsAll > bContainsAll;
        }

        int aTotal = accumulate(a.second.begin(), a.second.end(), 0);
        int bTotal = accumulate(b.second.begin(), b.second.end(), 0);
        return aTotal > bTotal;
        });

    string folderPath = "review_text";
    for (const auto& doc : docOccurrences) {
        cout << "Document: " << doc.first << " (Occurrences: " << accumulate(doc.second.begin(), doc.second.end(), 0) << ")\n";
        for (size_t i = 0; i < words.size(); ++i) {
            cout << "  \"" << words[i] << "\": " << doc.second[i] << "\n";
        }

        string filePath = folderPath + "/" + doc.first + ".txt";

        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        vector<string> docWords;
        string docWord;
        while (file >> docWord) {
            docWord.erase(remove_if(docWord.begin(), docWord.end(),
                [](unsigned char c) { return ispunct(c); }),
                docWord.end());
            transform(docWord.begin(), docWord.end(), docWord.begin(),
                [](unsigned char c) { return tolower(c); });
            docWords.push_back(docWord);
        }
        file.close();

        for (size_t i = 0; i < words.size(); ++i) {
            TrieNode* node = trie.search(words[i]);
            if (!node || !node->isEndOfWord) continue;

            for (const auto& docNode : node->wordData) {
                if (docNode.documentName == doc.first) {
                    for (const int& pos : docNode.position) {
                        vector<string> context = extractContext(docWords, pos - 1);
                        cout << "...";
                        for (const auto& ctxWord : context) {
                            cout << ctxWord << " ";
                        }
                        cout << "...\n";
                    }
                }
            }
        }
    }
}

void SearchEngine::Search_trie_sentence(const string& sentence) {
    if (sentence.front() != '"' || sentence.back() != '"') {
        cout << "Invalid sentence query. Make sure it starts and ends with a quotation mark." << endl;
        return;
    }

    string cleanSentence = sentence.substr(1, sentence.size() - 2); 
    vector<string> sentenceWords;
    istringstream ss(cleanSentence);
    string word;

    while (ss >> word) {
        word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
        sentenceWords.push_back(word);
    }

    vector<pair<string, int>> docOccurrences;

    for (auto& wordNode : trie.getRoot()->children) {
        for (const auto& docNode : wordNode.second->wordData) {
            int sentenceCount = 0;
            ifstream file("review_text/" + docNode.documentName + ".txt", ios::in);

            if (!file.is_open()) {
                cerr << "Could not open file for document: " << docNode.documentName << endl;
                continue;
            }

            vector<string> documentWords;
            while (file >> word) {
                word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
                transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
                documentWords.push_back(word);
            }

            for (size_t i = 0; i + sentenceWords.size() <= documentWords.size(); i++) {
                if (equal(sentenceWords.begin(), sentenceWords.end(), documentWords.begin() + i)) {
                    sentenceCount++;
                    size_t start = (i >= 5) ? i - 5 : 0;
                    size_t end = (i + sentenceWords.size() + 5 <= documentWords.size()) ? i + sentenceWords.size() + 5 : documentWords.size();
                    cout << "...";
                    for (size_t j = start; j < end; ++j) {
                        cout << documentWords[j] << " ";
                    }
                    cout << "...\n";
                }
            }

            if (sentenceCount > 0) {
                docOccurrences.emplace_back(docNode.documentName, sentenceCount);
            }
        }
    }

    sort(docOccurrences.begin(), docOccurrences.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
        });

    for (const auto& doc : docOccurrences) {
        cout << "Document: " << doc.first << " (Sentence occurrences: " << doc.second << ")\n";
    }
}

void SearchEngine::Search_trie_subtract(const string& word1, const string& word2) {
    TrieNode* node1 = trie.search(word1);
    TrieNode* node2 = trie.search(word2);

    if (!node1 || !node1->isEndOfWord) {
        cout << "Word \"" << word1 << "\" not found in the trie." << endl;
        return;
    }

    vector<string> validDocs;

    for (const auto& doc : node1->wordData) {
        validDocs.push_back(doc.documentName);
    }

    if (node2 && node2->isEndOfWord) {
        for (const auto& doc : node2->wordData) {
            validDocs.erase(remove(validDocs.begin(), validDocs.end(), doc.documentName), validDocs.end());
        }
    }

    if (validDocs.empty()) {
        cout << "No documents contain \"" << word1 << "\" without \"" << word2 << "\"." << endl;
        return;
    }

    string folderPath = "review_text"; 

    cout << "Documents containing \"" << word1 << "\" but not \"" << word2 << "\":\n";
    for (const string& docName : validDocs) {
        cout << "Document: " << docName << "\n";

        string filePath = folderPath + "/" + docName + ".txt";
        ifstream file(filePath, ios::in);
        if (!file.is_open()) {
            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
            continue;
        }

        vector<string> words;
        string word;
        while (file >> word) {
            word.erase(remove_if(word.begin(), word.end(),
                [](unsigned char c) { return ispunct(c); }),
                word.end());
            transform(word.begin(), word.end(), word.begin(),
                [](unsigned char c) { return tolower(c); });
            words.push_back(word);
        }
        file.close();

        for (const auto& docNode : node1->wordData) {
            if (docNode.documentName == docName) {
                for (const int& pos : docNode.position) {
                    vector<string> context = extractContext(words, pos - 1); 
                    cout << "...";
                    for (const auto& ctxWord : context) {
                        cout << ctxWord << " ";
                    }
                    cout << "...\n";
                }
            }
        }
    }
}

//void SearchEngine::Search_trie_sentence(const string& sentence) {
//    if (sentence.front() != '"' || sentence.back() != '"') {
//        cout << "Invalid sentence query. Make sure it starts and ends with a quotation mark." << endl;
//        return;
//    }
//
//    string cleanSentence = sentence.substr(1, sentence.size() - 2);
//    vector<string> sentenceWords;
//    istringstream ss(cleanSentence);
//    string word;
//
//    while (ss >> word) {
//        word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//        sentenceWords.push_back(word);
//    }
//
//    vector<pair<string, int>> docOccurrences;
//
//    for (auto& wordNode : trie.getRoot()->children) {
//        for (const auto& docNode : wordNode.second->wordData) {
//            int sentenceCount = 0;
//            ifstream file("review_text/" + docNode.documentName + ".txt", ios::in);
//
//            if (!file.is_open()) {
//                cerr << "Could not open file for document: " << docNode.documentName << endl;
//                continue;
//            }
//
//            vector<string> documentWords;
//            while (file >> word) {
//                word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//                transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//                documentWords.push_back(word);
//            }
//
//            cout << "Processing Document: " << docNode.documentName << endl;
//
//            for (size_t i = 0; i + sentenceWords.size() <= documentWords.size(); i++) {
//                if (equal(sentenceWords.begin(), sentenceWords.end(), documentWords.begin() + i)) {
//                    sentenceCount++;
//
//                    // Print context
//                    size_t start = (i >= 5) ? i - 5 : 0;
//                    size_t end = (i + sentenceWords.size() + 5 <= documentWords.size()) ? i + sentenceWords.size() + 5 : documentWords.size();
//                    cout << "...";
//                    for (size_t j = start; j < end; ++j) {
//                        cout << documentWords[j] << " ";
//                    }
//                    cout << "...\n";
//                }
//            }
//
//            if (sentenceCount > 0) {
//                docOccurrences.emplace_back(docNode.documentName, sentenceCount);
//            }
//        }
//    }
//
//    // Sort and display results
//    sort(docOccurrences.begin(), docOccurrences.end(), [](const auto& a, const auto& b) {
//        return a.second > b.second;
//        });
//
//    cout << "\nSummary of Sentence Occurrences:\n";
//    for (const auto& doc : docOccurrences) {
//        cout << "Document: " << doc.first << " (Sentence occurrences: " << doc.second << ")\n";
//    }
//}

//void SearchEngine::Search_subtract(SearchEngine& engine, const string& word1, const string& word2) {
//    if (word1.empty() || word2.empty()) {
//        cout << "Both words must be non-empty.\n";
//        return;
//    }
//
//    // Find documents containing word1
//    auto it1 = engine.hashmap.find(word1);
//    if (it1 == engine.hashmap.end()) {
//        cout << "Word \"" << word1 << "\" not found in the search engine.\n";
//        return;
//    }
//
//    // Find documents containing word2
//    auto it2 = engine.hashmap.find(word2);
//
//    // Retrieve document lists for both words
//    const auto& docList1 = it1->second;
//    vector<string> docsWithWord1;
//    vector<string> docsWithWord2; // Use vector instead of unordered_set
//
//    // Add documents containing word1 to a list
//    for (const auto& doc : docList1) {
//        docsWithWord1.push_back(doc.documentName);
//    }
//
//    // Add documents containing word2 to a vector (if it exists)
//    if (it2 != engine.hashmap.end()) {
//        const auto& docList2 = it2->second;
//        for (const auto& doc : docList2) {
//            docsWithWord2.push_back(doc.documentName);
//        }
//    }
//
//    // Filter documents: Keep only those with word1 but not word2
//    vector<string> resultDocs;
//    unordered_map<string, vector<int>> word1Positions; // To store positions of word1 for context
//
//    for (const auto& doc : docList1) {
//        // Check if the document with word1 is not in the documents with word2
//        bool found = false;
//        for (const auto& docWithWord2 : docsWithWord2) {
//            if (doc.documentName == docWithWord2) {
//                found = true;
//                break;
//            }
//        }
//
//        if (!found) {
//            resultDocs.push_back(doc.documentName);
//            word1Positions[doc.documentName] = doc.position; // Store positions of word1
//        }
//    }
//
//    // Output results
//    cout << "Documents containing \"" << word1 << "\" but not \"" << word2 << "\":\n";
//    if (resultDocs.empty()) {
//        cout << "No documents found.\n";
//        return;
//    }
//
//    string folderPath = "review_text"; // Adjust the folder path as needed
//
//    for (const auto& docName : resultDocs) {
//        cout << "Document: " << docName << "\n";
//
//        // Open the document to scan its content
//        string filePath = folderPath + "/" + docName + ".txt";
//        ifstream file(filePath, ios::in);
//        if (!file.is_open()) {
//            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the document into a vector of words
//        vector<string> words;
//        string docWord;
//        while (file >> docWord) {
//            docWord.erase(remove_if(docWord.begin(), docWord.end(), [](unsigned char c) { return ispunct(c); }), docWord.end());
//            transform(docWord.begin(), docWord.end(), docWord.begin(), [](unsigned char c) { return tolower(c); });
//            words.push_back(docWord);
//        }
//        file.close();
//
//        // Extract and print context for each occurrence of word1
//        const auto& positions = word1Positions[docName];
//        for (int pos : positions) {
//            vector<string> context = extractContext(words, pos - 1, 5); // Extract 5 words before and after
//            cout << "...";
//            for (const string& ctxWord : context) {
//                cout << ctxWord << " ";
//            }
//            cout << "...\n";
//        }
//    }
//}



//void SearchEngine::Search_subtract(SearchEngine& engine, const string& word1, const string& word2) {
//    if (word1.empty() || word2.empty()) {
//        cout << "Both words must be non-empty.\n";
//        return;
//    }
//
//    // Find documents containing word1
//    auto it1 = engine.hashmap.find(word1);
//    if (it1 == engine.hashmap.end()) {
//        cout << "Word \"" << word1 << "\" not found in the search engine.\n";
//        return;
//    }
//
//    // Find documents containing word2
//    auto it2 = engine.hashmap.find(word2);
//
//    // Retrieve document lists for both words
//    const auto& docList1 = it1->second;
//    vector<string> docsWithWord1;
//    unordered_set<string> docsWithWord2; // Use a set for quick lookup
//
//    // Add documents containing word1 to a list
//    for (const auto& doc : docList1) {
//        docsWithWord1.push_back(doc.documentName);
//    }
//
//    // Add documents containing word2 to a set (if it exists)
//    if (it2 != engine.hashmap.end()) {
//        const auto& docList2 = it2->second;
//        for (const auto& doc : docList2) {
//            docsWithWord2.insert(doc.documentName);
//        }
//    }
//
//    // Filter documents: Keep only those with word1 but not word2
//    vector<string> resultDocs;
//    unordered_map<string, vector<int>> word1Positions; // To store positions of word1 for context
//
//    for (const auto& doc : docList1) {
//        if (docsWithWord2.find(doc.documentName) == docsWithWord2.end()) {
//            resultDocs.push_back(doc.documentName);
//            word1Positions[doc.documentName] = doc.position; // Store positions of word1
//        }
//    }
//
//    // Output results
//    cout << "Documents containing \"" << word1 << "\" but not \"" << word2 << "\":\n";
//    if (resultDocs.empty()) {
//        cout << "No documents found.\n";
//        return;
//    }
//
//    string folderPath = "review_text"; // Adjust the folder path as needed
//
//    for (const auto& docName : resultDocs) {
//        cout << "Document: " << docName << "\n";
//
//        // Open the document to scan its content
//        string filePath = folderPath + "/" + docName + ".txt";
//        ifstream file(filePath, ios::in);
//        if (!file.is_open()) {
//            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the document into a vector of words
//        vector<string> words;
//        string docWord;
//        while (file >> docWord) {
//            docWord.erase(remove_if(docWord.begin(), docWord.end(), [](unsigned char c) { return ispunct(c); }), docWord.end());
//            transform(docWord.begin(), docWord.end(), docWord.begin(), [](unsigned char c) { return tolower(c); });
//            words.push_back(docWord);
//        }
//        file.close();
//
//        // Extract and print context for each occurrence of word1
//        const auto& positions = word1Positions[docName];
//        for (int pos : positions) {
//            vector<string> context = extractContext(words, pos - 1, 5); // Extract 5 words before and after
//            cout << "...";
//            for (const string& ctxWord : context) {
//                cout << ctxWord << " ";
//            }
//            cout << "...\n";
//        }
//    }
//}




//
//void SearchEngine::Search_sentence(SearchEngine& engine, const string& query) {
//    // Check if the query is a sentence (starts and ends with ")
//    if (query.front() != '"' || query.back() != '"') {
//        cout << "Invalid sentence query. Make sure the query starts and ends with quotation marks.\n";
//        return;
//    }
//
//    // Extract the sentence and tokenize it
//    string sentence = query.substr(1, query.size() - 2); // Remove surrounding quotes
//    istringstream stream(sentence);
//    vector<string> sentenceWords;
//    string word;
//    while (stream >> word) {
//        // Clean and normalize each word
//        word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//        sentenceWords.push_back(word);
//    }
//
//    if (sentenceWords.empty()) {
//        cout << "The sentence contains no searchable words.\n";
//        return;
//    }
//
//    map<string, vector<int>> sentenceOccurrences; // Map to store sentence occurrences and positions per document
//    string folderPath = "review_text";            // Adjust the folder path as needed
//
//    // Iterate over the hashmap to process all documents
//    for (const auto& pair : engine.hashmap) {
//        const string& word = pair.first;                   // Access the key (word)
//        const vector<WordInDocument>& docList = pair.second; // Access the value (docList)
//
//        for (const auto& doc : docList) {
//            const string& docName = doc.documentName;
//
//            // Open the document to scan its content
//            string filePath = folderPath + "/" + docName + ".txt";
//            ifstream file(filePath, ios::in);
//            if (!file.is_open()) {
//                cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//                continue;
//            }
//
//            // Read the document into a vector of words
//            vector<string> words;
//            while (file >> word) {
//                word.erase(remove_if(word.begin(), word.end(),
//                    [](unsigned char c) { return ispunct(c); }),
//                    word.end());
//                transform(word.begin(), word.end(), word.begin(),
//                    [](unsigned char c) { return tolower(c); });
//                words.push_back(word);
//            }
//            file.close();
//
//            // Check for sentence occurrences
//            vector<int> positions; // Store positions of occurrences
//            for (size_t i = 0; i + sentenceWords.size() <= words.size(); ++i) {
//                if (equal(sentenceWords.begin(), sentenceWords.end(), words.begin() + i)) {
//                    positions.push_back(i); // Store starting position of the match
//                }
//            }
//
//            if (!positions.empty()) {
//                sentenceOccurrences[docName] = positions;
//            }
//        }
//    }
//
//    // Sort documents by the number of occurrences
//    vector<pair<string, vector<int>>> rankedDocs(sentenceOccurrences.begin(), sentenceOccurrences.end());
//    sort(rankedDocs.begin(), rankedDocs.end(),
//        [](const auto& a, const auto& b) { return a.second.size() > b.second.size(); });
//
//    // Output results
//    cout << "Documents containing the sentence \"" << sentence << "\":\n";
//    for (const auto& doc : rankedDocs) {
//        const string& docName = doc.first;
//        const vector<int>& positions = doc.second;
//        cout << "Document: " << docName << " (Occurrences: " << positions.size() << ")\n";
//
//        // Open the document again to extract and display context
//        string filePath = folderPath + "/" + docName + ".txt";
//        ifstream file(filePath, ios::in);
//        if (!file.is_open()) {
//            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the document into a vector of words
//        vector<string> words;
//        while (file >> word) {
//            word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//            transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//            words.push_back(word);
//        }
//        file.close();
//
//        // Extract and print context for each occurrence of the sentence
//        for (int pos : positions) {
//            vector<string> context = extractContext(words, pos, 5); // Extract 5 words before and after
//            cout << "...";
//            for (const string& ctxWord : context) {
//                cout << ctxWord << " ";
//            }
//            cout << "...\n";
//        }
//    }
//}


//void SearchEngine::Search_sentence(SearchEngine& engine, const string& query) {
//    // Check if the query is a sentence (starts and ends with ")
//    if (query.front() != '"' || query.back() != '"') {
//        cout << "Invalid sentence query. Make sure the query starts and ends with quotation marks.\n";
//        return;
//    }
//
//    // Extract the sentence and tokenize it
//    string sentence = query.substr(1, query.size() - 2); // Remove surrounding quotes
//    istringstream stream(sentence);
//    vector<string> sentenceWords;
//    string word;
//    while (stream >> word) {
//        // Clean and normalize each word
//        word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//        sentenceWords.push_back(word);
//    }
//
//    if (sentenceWords.empty()) {
//        cout << "The sentence contains no searchable words.\n";
//        return;
//    }
//
//    map<string, int> sentenceOccurrences; // Map to store sentence occurrences per document
//    string folderPath = "review_text";    // Adjust the folder path as needed
//
//    // Iterate over all indexed words to find sentence matches
//    for (const auto& [word, docList] : engine.hashmap) {
//        for (const auto& doc : docList) {
//            const string& docName = doc.documentName;
//
//            // Open the document to scan its content
//            string filePath = folderPath + "/" + docName + ".txt";
//            ifstream file(filePath, ios::in);
//            if (!file.is_open()) {
//                cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//                continue;
//            }
//
//            // Read the document into a vector of words
//            vector<string> words;
//            while (file >> word) {
//                word.erase(remove_if(word.begin(), word.end(), [](unsigned char c) { return ispunct(c); }), word.end());
//                transform(word.begin(), word.end(), word.begin(), [](unsigned char c) { return tolower(c); });
//                words.push_back(word);
//            }
//            file.close();
//
//            // Check for sentence occurrences
//            int occurrences = 0;
//            for (size_t i = 0; i + sentenceWords.size() <= words.size(); ++i) {
//                if (equal(sentenceWords.begin(), sentenceWords.end(), words.begin() + i)) {
//                    occurrences++;
//                }
//            }
//
//            if (occurrences > 0) {
//                sentenceOccurrences[docName] += occurrences;
//            }
//        }
//    }
//
//    // Sort documents by the number of occurrences
//    vector<pair<string, int>> rankedDocs(sentenceOccurrences.begin(), sentenceOccurrences.end());
//    sort(rankedDocs.begin(), rankedDocs.end(),
//        [](const auto& a, const auto& b) { return a.second > b.second; });
//
//    // Output results
//    cout << "Documents containing the sentence \"" << sentence << "\":\n";
//    for (const auto& [docName, count] : rankedDocs) {
//        cout << "Document: " << docName << " (Occurrences: " << count << ")\n";
//    }
//}




//void SearchEngine::Search_hashmap_1word(SearchEngine& engine, const string& query) {
//    auto it = engine.hashmap.find(query); // Search for the word in hashmap
//    if (it == engine.hashmap.end()) {
//        cout << "Word \"" << query << "\" not found in the search engine.\n";
//        return;
//    }
//
//    const auto& docList = it->second; // Retrieve the list of documents containing the word
//    cout << "Word \"" << query << "\" found in " << docList.size() << " documents.\n";
//
//    string FolderPath = "review_text"; // Adjust folder path as needed
//
//    // Iterate over all documents containing the word
//    for (const auto& doc : docList) {
//        const string& docName = doc.documentName;
//        cout << "Document: " << docName << " (Occurrences: " << doc.position.size() << ")\n";
//
//        // Construct the file path for the document
//        string filePath = FolderPath + "/" + docName + ".txt";
//
//        ifstream file(filePath, ios::in);
//        if (!file.is_open()) {
//            cerr << "Error: Unable to open file " << filePath << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the file content into a vector of words
//        vector<string> words;
//        string word;
//        while (file >> word) {
//            // Clean and normalize the word (remove punctuation and convert to lowercase)
//            word.erase(remove_if(word.begin(), word.end(),
//                [](unsigned char c) { return ispunct(c); }),
//                word.end());
//            transform(word.begin(), word.end(), word.begin(),
//                [](unsigned char c) { return tolower(c); });
//            words.push_back(word);
//        }
//        file.close();
//
//        // Extract and print context for each occurrence of the word
//        for (const auto& pos : doc.position) {
//            vector<string> context = extractContext(words, pos - 1); // Adjust for 0-based indexing
//            cout << "...";
//            for (const auto& ctxWord : context) {
//                cout << ctxWord << " ";
//            }
//            cout << "...\n";
//        }
//    }
//}


//void SearchEngine::Search_hashmap_1word(SearchEngine& engine, const string& query) {
//    auto it = engine.hashmap.find(query); // Search for the word in hashmap
//    if (it == engine.hashmap.end()) {
//        cout << "Word \"" << query << "\" not found in the search engine.\n";
//        return;
//    }
//
//    const auto& docList = it->second;  
//
//    
//    vector<pair<string, int>> rankedDocs = rankDocuments(docList, query);
//
//    string FolderPath = "review_text";
//
//
//    for (const pair<string, int>& doc : rankedDocs) {
//        const string& docName = doc.first;
//        int count = doc.second;
//
//
//
//        cout << "Document: " << docName << " (Occurrences: " << count << ")\n";
//
//        string filePath = FolderPath + "/" + docName + ".txt";
//
//        ifstream file(filePath, ios::in);
//        if (!file.is_open()) {
//            cerr << "Error: Unable to open file " << docName << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the file content into a vector of words
//        vector<string> words;
//        string word;
//        while (file >> word) {
//            word.erase(remove_if(word.begin(), word.end(),
//                [](unsigned char c) { return ispunct(c); }),
//                word.end());
//
//            transform(word.begin(), word.end(), word.begin(),
//                [](unsigned char c) { return tolower(c); });
//
//            words.push_back(word);
//        }
//        file.close();
//
//        // Extract context (5 words before and after each occurrence of the query)
//        for (const auto& pos : docList[0].position) {
//            vector<string> context = extractContext(words, pos - 1); // offset 0
//            cout << "...";
//            for (const auto& ctxWord : context) {
//                cout << ctxWord << " ";
//            }
//            cout << "...\n";
//        }
//    }
//}



//void SearchEngine::Search_hashmap_1word(SearchEngine& engine, const string& query) {
//    auto it = engine.hashmap.find(query); // Search for the word in hashmap
//    if (it == engine.hashmap.end()) {
//        std::cout << "Word \"" << query << "\" not found in the search engine.\n";
//        return;
//    }
//
//    const auto& docList = it->second; // Retrieve the list of documents containing the word
//
//    // Rank documents by the number of occurrences
//    vector<pair<string, int>> rankedDocs = rankDocuments(docList, query);
//
//    for (const auto& [docName, count] : rankedDocs) {
//        cout << "Document: " << docName << " (Occurrences: " << count << ")\n";
//
//        // Open the document to retrieve its content
//        ifstream file(docName);
//        if (!file.is_open()) {
//            std::cerr << "Error: Unable to open file " << docName << ". Skipping...\n";
//            continue;
//        }
//
//        // Read the file content into a vector of words
//        std::vector<std::string> words;
//        std::string word;
//        while (file >> word) {
//            // Clean and process the word (removing punctuation and converting to lowercase)
//            word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());
//            std::transform(word.begin(), word.end(), word.begin(), ::tolower);
//            words.push_back(word);
//        }
//        file.close();
//
//        // Extract context (5 words before and after each occurrence of the query)
//        for (const auto& pos : docList[0].position) { // Use the position vector from WordInDocument
//            std::vector<std::string> context = extractContext(words, pos - 1); // Adjust for 0-based index
//            std::cout << "...";
//            for (const auto& ctxWord : context) {
//                std::cout << ctxWord << " ";
//            }
//            std::cout << "...\n";
//        }
//    }
//}
