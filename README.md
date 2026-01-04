# 🔍 Search Engine

A C++ implementation of a text search engine built to explore and learn fundamental data structures:  **Trie** and **Hash Map**.  This project demonstrates how these data structures can be applied to real-world problems like document indexing and text retrieval.

## 📚 About This Project

This project was developed as an educational exercise to understand and implement: 

- **Trie (Prefix Tree)**: A tree-like data structure for efficient word storage and retrieval
- **Hash Map (Unordered Map)**: A key-value data structure for O(1) average-case lookups
- **Document Indexing**: Building inverted indices for fast text search
- **Text Processing**: Parsing, normalizing, and tokenizing text documents

The search engine crawls text files, builds an index using both data structures, and supports various search operations. 

## ✨ Features

### Dual Implementation
The search engine provides two parallel implementations for comparison:
- **Hash Map-based indexing** (`unordered_map`)
- **Trie-based indexing** (custom implementation)

### Search Capabilities
| Search Type | Description |
|-------------|-------------|
| **Single Word** | Find all documents containing a specific word |
| **Two Words (OR)** | Find documents containing either word |
| **Multiple Words** | Search for documents with any combination of words |
| **Exact Phrase** | Search for an exact sentence/phrase (quoted) |
| **Subtraction** | Find documents with word1 but NOT word2 |

### Additional Features
- 📄 Document crawling and indexing
- 💾 Index serialization (dump/load to file)
- 📊 Ranked results by word frequency
- 📝 Context extraction (shows 5 words before/after matches)
- ⏱️ Performance timing for indexing operations

## 🏗️ Project Structure

```
Search-Engine-/
├── Bscs23107_SearchEngine.cpp    # Main driver program
├── bscs23107_SearchEngine.h      # SearchEngine class implementation
├── bscs23107_Trie.h              # Trie data structure implementation
├── bscs23107_WordInDocument.h    # Helper class for word-document mapping
└── README.md
```

## 🔧 Data Structures Explained

### Trie (Prefix Tree)
```
        root
       / | \
      a  b  c
     /       \
    p         a
   /           \
  p             t
 /
l
e
(apple)
```
- Each node contains a map of children and document data
- Efficient for prefix-based searches
- Memory efficient for words with common prefixes

### Hash Map
```
"hello" → [doc1: pos(5,23,45), doc2: pos(12,67)]
"world" → [doc1: pos(6,24), doc3: pos(8)]
```
- O(1) average lookup time
- Stores word → document mappings with positions

## 🚀 Getting Started

### Prerequisites
- C++17 or higher
- A C++ compiler (g++, clang++, MSVC)

### Compilation

```bash
g++ -std=c++17 -o search_engine Bscs23107_SearchEngine.cpp
```

### Usage

1. **Prepare your documents**: Place text files in a folder (e.g., `review_text/`)
   - Files should be named `review_1.txt`, `review_2.txt`, etc.

2. **Run the search engine**:
```bash
./search_engine
```

### Example Operations

```cpp
SearchEngine engine;

// Crawl and index documents using Hash Map
string folderPath = "review_text";
engine.crawlDoc(folderPath);

// Or use Trie-based indexing
engine.crawlDoc_trie(folderPath);

// Save index to file
engine.DumpSearchEngine("index.txt");
engine.DumpSearchEngine_trie("trie_index.txt");

// Load previously saved index
engine.loadSearchEngine("index. txt");

// Perform searches
engine.Search_hashmap_1word(engine, "example");
engine.Search_hashmap_twoWords(engine, "good", "bad");
engine.Search_sentence(engine, "\"exact phrase search\"");
engine.Search_subtract(engine, "include", "exclude");
```

## 📖 API Reference

### Hash Map Methods
| Method | Description |
|--------|-------------|
| `crawlDoc(folderPath)` | Index all documents in folder |
| `DumpSearchEngine(path)` | Save index to file |
| `loadSearchEngine(path)` | Load index from file |
| `Search_hashmap_1word(engine, query)` | Single word search |
| `Search_hashmap_twoWords(engine, word1, word2)` | Two word OR search |
| `Search_hashmap_multipleWords(engine, words)` | Multiple word search |
| `Search_sentence(engine, query)` | Exact phrase search |
| `Search_subtract(engine, word1, word2)` | Subtraction search |

### Trie Methods
| Method | Description |
|--------|-------------|
| `crawlDoc_trie(folderPath)` | Index using Trie |
| `DumpSearchEngine_trie(path)` | Save Trie to file |
| `loadSearchEngine_trie(path)` | Load Trie from file |
| `Search_trie_1word(query)` | Single word search |
| `Search_trie_twoWords(word1, word2)` | Two word search |
| `Search_trie_multipleWords(words)` | Multiple word search |
| `Search_trie_sentence(sentence)` | Phrase search |
| `Search_trie_subtract(word1, word2)` | Subtraction search |

## 🎓 Learning Outcomes

Through this project, I learned: 

1. **Trie Data Structure**
   - Node-based tree implementation
   - Prefix sharing for memory efficiency
   - Recursive traversal algorithms

2. **Hash Map Operations**
   - Collision handling with chaining
   - O(1) lookup complexity
   - Iterating over key-value pairs

3. **Text Processing**
   - Tokenization and normalization
   - Punctuation removal
   - Case-insensitive searching

4. **File I/O**
   - Reading/writing index files
   - Document crawling
   - Serialization/deserialization

5. **Algorithm Design**
   - Document ranking by relevance
   - Context extraction
   - Set operations (union, difference)

## 🔮 Future Improvements

- [ ] Add support for wildcard searches
- [ ] Implement TF-IDF ranking
- [ ] Add multi-threading for faster indexing
- [ ] Create a GUI interface
- [ ] Add support for different file formats (PDF, DOCX)
- [ ] Implement auto-complete using Trie

## 📝 License

This project is open source and available for educational purposes.

## 👤 Author

**BSCS23107**

---

*This project was created as part of a data structures learning journey to understand the practical applications of Tries and Hash Maps in building search engines.*
