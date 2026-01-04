#include <iostream>
#include "SearchEngine.h"

using namespace std;

void displayMenu() {

    system("pause");
    system("cls");
    cout << "\nSearch Engine Menu:\n";
    cout << "1. Search for a word\n";
    cout << "2. Search for two words\n";
    cout << "3. Search for multiple words\n";
    cout << "4. Search for a sentence\n";
    cout << "5. Subtract search (Word1 - Word2)\n";
    cout << "-1. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    SearchEngine searchEngine;
    string hashFile = "searchEngine3.dat";
    string trieFile = "searchEngine_trie3.dat";

    // Load options for both structures
    searchEngine.loadSearchEngine(hashFile);
    searchEngine.loadSearchEngine_trie(trieFile);

    int choice;
    do {
		
        cout << "\nChoose data structure:\n";
        cout << "1. Hashmap\n";
        cout << "2. Trie\n";
        cout << "-1. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == -1) break;

        if (choice != 1 && choice != 2) {
            cout << "Invalid choice. Please try again.\n";
            continue;
        }

        bool useHash = (choice == 1);
        cin.ignore(); // Clear input buffer

        int action;
        do {
            displayMenu();
            cin >> action;
            cin.ignore(); // Clear input buffer

            if (action == -1) break;

            switch (action) {
            case 1: {
                cout << "Enter a word to search: ";
                string word;
                getline(cin, word);
                if (useHash) {
                    searchEngine.Search_hashmap_1word(searchEngine, word);
                }
                else {
                    searchEngine.Search_trie_1word(word);
                }
                
                break;
            }
            case 2: {
                cout << "Enter the first word: ";
                string word1;
                getline(cin, word1);
                cout << "Enter the second word: ";
                string word2;
                getline(cin, word2);
                if (useHash) {
                    searchEngine.Search_hashmap_twoWords(searchEngine, word1, word2);
                }
                else {
                    searchEngine.Search_trie_twoWords(word1, word2);
                }
                
                break;
            }
            case 3: {
                cout << "Enter words separated by space: ";
                string input;
                getline(cin, input);
                istringstream iss(input);
                vector<string> words;
                string word;
                while (iss >> word) {
                    words.push_back(word);
                }
                if (useHash) {
                    searchEngine.Search_hashmap_multipleWords(searchEngine, words);
                }
                else {
                    searchEngine.Search_trie_multipleWords(words);
                }
                break;
            }
            case 4: {
                cout << "Enter a sentence (in quotes): ";
                string sentence;
                getline(cin, sentence);
                if (useHash) {
                    searchEngine.Search_sentence(searchEngine, sentence);
                }
                else {
                    searchEngine.Search_trie_sentence(sentence);
                }
                break;
            }
            case 5: {
                cout << "Enter the first word: ";
                string word1;
                getline(cin, word1);
                cout << "Enter the second word: ";
                string word2;
                getline(cin, word2);
                if (useHash) {
                    searchEngine.Search_subtract(searchEngine, word1, word2);
                }
                else {
                    searchEngine.Search_trie_subtract(word1, word2);
                }
                break;
            }
            default:
                cout << "Invalid choice. Please try again.\n";
                break;
            }
        } while (action != -1);

    } while (choice != -1);

    cout << "Exiting program. Goodbye!\n";
    return 0;
}









































//
//
//#include <iostream>
//#include "SearchEngine.h"
//using namespace std;
//
//
//int main()
//{
//	SearchEngine searchEngine;
//	string FolderPath = "review_text";
//
//	//we have 2 files searchEngine(100k) and searchEngine2(10k)
//	
//	searchEngine.crawlDoc(FolderPath);
//	searchEngine.DumpSearchEngine("searchEngine3.dat");
//	//searchEngine.printSearchEngine(searchEngine);
//	//searchEngine.loadSearchEngine("searchEngine2.dat"); 
//	////searchEngine.printSearchEngine(searchEngine);
//
//	//string query;
//	//cout << "Enter a word to search: ";
//	//getline(cin, query);
//
//	//string query2;
//	//cout << "Enter a second word to search: ";
//	//getline(cin, query2);
//
//	//string query3;
//	//cout << "Enter a third word to search: ";
//	//getline(cin, query3);
//
//	//string query4;
//	//cout << "Enter a fourth word to search: ";
//	//getline(cin, query4);
//
//	//////searchEngine.Search_hashmap_1word(searchEngine, query);
//	//////searchEngine.Search_hashmap_twoWords(searchEngine, query, query2);
//
//	//vector<string> queryWords = { query, query2 , query3 , query4 };
//	//searchEngine.Search_hashmap_multipleWords(searchEngine, queryWords);
//
//	//searchEngine.Search_sentence(searchEngine, query);
//
//	//searchEngine.Search_subtract(searchEngine, query, query2);
//
//	////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	// we have 2 files trie(100k) and trie2(10k) 
//	//Trie trie;
//
//	searchEngine.crawlDoc_trie(FolderPath);
//	searchEngine.DumpSearchEngine_trie("searchEngine_trie3.dat");
//	//searchEngine.loadSearchEngine_trie("searchEngine_trie2.dat");
//	//searchEngine.printTrieContents();
//	//searchEngine.Search_trie_1word(query);
//	//searchEngine.Search_trie_twoWords(query, query2);
//	//searchEngine.Search_trie_multipleWords(queryWords);
//
//
//
//
//
//
//
//
//	return 0;	
//}
