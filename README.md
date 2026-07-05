# 🚀 RapidSearch - In-Memory Search Engine (C++)

RapidSearch is a lightweight in-memory search engine built in C++. It indexes text documents using an inverted index to provide fast keyword-based search with low query latency.

## ✨ Features

- Fast keyword search using an Inverted Index
- Case-insensitive search
- Document tokenization and normalization
- Loads multiple text documents automatically
- Modular Object-Oriented Design
- Query latency benchmarking using `std::chrono`

## 🛠️ Tech Stack

- C++17
- STL
- unordered_map
- unordered_set
- filesystem
- chrono

## 📂 Project Structure

```
rapid-search-engine/
│
├── include/
├── src/
├── data/
├── tests/
├── docs/
├── README.md
└── CMakeLists.txt
```

## 🚀 How to Run

```bash
g++ src/*.cpp -Iinclude -std=c++17 -o RapidSearch
./RapidSearch
```

## 📖 Current Architecture

```
Text Files
     │
     ▼
Document Loader
     │
     ▼
Tokenizer
     │
     ▼
Inverted Index
     │
     ▼
Search Engine
```

## 📈 Current Complexity

| Operation | Complexity |
|----------|------------|
| Build Index | O(Total Words) |
| Search | O(1) Average |
| Tokenization | O(Document Length) |

## 🔮 Planned Features

- Trie-based Prefix Search
- TF-IDF Ranking
- LRU Cache
- Fuzzy Search (Levenshtein Distance)
- Boolean Search
- Multi-word Query Processing

## 👨‍💻 Author

**Matheswaran S**