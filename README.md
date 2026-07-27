# 🚀 RapidSearch – High-Performance In-Memory Search Engine

<p align="center">

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge)
![CMake](https://img.shields.io/badge/CMake-Build-success?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)

</p>

RapidSearch is a **high-performance in-memory search engine** implemented in **Modern C++17**.

It combines multiple classical Information Retrieval techniques including **Inverted Indexing**, **Trie-based Autocomplete**, **TF-IDF Ranking**, **Fuzzy Search**, **Phrase Search**, **Wildcard Search**, **Boolean Retrieval**, **LRU Query Caching**, **Persistent Index Storage**, and **Parallel Index Construction** to deliver fast and scalable text search.

The goal of this project is to demonstrate how real-world search engines are built while emphasizing **efficient data structures**, **clean software architecture**, and **low query latency**.

---

# 📸 Demo

RapidSearch supports multiple search capabilities including exact search, Boolean retrieval, phrase search, wildcard search, fuzzy search, and LRU query caching.

### Core Search Features

<p align="center">
  <img src="images/demo1.png" alt="RapidSearch Demo 1" width="850">
</p>

**Demonstrated Features:**
- ✅ Exact Search
- ✅ TF-IDF Ranking
- ✅ Boolean Search (AND / OR / NOT)
- ✅ Phrase Search

---

### Advanced Search Features

<p align="center">
  <img src="images/demo2.png" alt="RapidSearch Demo 2" width="850">
</p>

**Demonstrated Features:**
- ✅ Wildcard Search
- ✅ Prefix Search
- ✅ Fuzzy Search (Levenshtein Distance)
- ✅ LRU Cache (Cache Hit/Miss)
- ✅ Search Performance & Cache Statistics

---

# ✨ Features

| Feature | Status |
|----------|:------:|
| Exact Search | ✅ |
| Prefix Search (Trie) | ✅ |
| Wildcard Search (`app*`, `*ing`) | ✅ |
| Phrase Search | ✅ |
| Boolean Search (AND / OR / NOT) | ✅ |
| Multi-word Search | ✅ |
| Fuzzy Search (Levenshtein Distance) | ✅ |
| Trie Autocomplete | ✅ |
| Inverted Index | ✅ |
| TF-IDF Inspired Ranking | ✅ |
| LRU Query Cache | ✅ |
| Persistent Index Storage | ✅ |
| Parallel Index Construction | ✅ |
| Query Benchmarking | ✅ |
| Modern C++17 | ✅ |

---

## 🏗 Architecture

![Architecture](images/architecture.png)

RapidSearch follows a modular architecture that separates query execution from index construction.

During search, the SearchEngine coordinates query parsing, Trie-based prefix lookup, inverted index retrieval, TF-IDF ranking, and LRU query caching to produce ranked search results.

During indexing, documents are loaded, tokenized, normalized, and processed in parallel to build both the Trie and Inverted Index. The generated index is persisted to disk (`index.txt`) to enable faster startup in future runs.

---

# 🧠 Algorithms & Data Structures

RapidSearch makes use of several classical algorithms and efficient data structures.

| Component | Technique |
|-----------|-----------|
| Indexing | Inverted Index |
| Prefix Search | Trie |
| Autocomplete | Trie DFS |
| Ranking | TF-IDF Inspired Scoring |
| Fuzzy Search | Levenshtein Edit Distance |
| Boolean Queries | Set Operations |
| Cache | LRU Cache |
| Storage | Persistent Serialized Index |
| Parallelism | std::thread |
| Benchmarking | std::chrono |

---

# 📁 Project Structure

```text
RapidSearch
│
├── data/
│   ├── doc1.txt
│   ├── doc2.txt
│   └── doc3.txt
│
├── docs/
│   ├── algorithms.md
│   └── design.md
│
├── images/
│   ├── architecture.png
│   ├── demo1.png
│   └── demo2.png
│
├── include/
│   ├── Document.h
│   ├── FuzzySearch.h
│   ├── InvertedIndex.h
│   ├── LRUCache.h
│   ├── Ranker.h
│   ├── SearchEngine.h
│   ├── SearchResult.h
│   ├── Trie.h
│   └── Utils.h
│
├── src/
│   ├── Document.cpp
│   ├── FuzzySearch.cpp
│   ├── InvertedIndex.cpp
│   ├── LRUCache.cpp
│   ├── main.cpp
│   ├── Ranker.cpp
│   ├── SearchEngine.cpp
│   ├── Trie.cpp
│   └── Utils.cpp
│
├── tests/
│   ├── TrieTests.cpp
│   ├── CacheTests.cpp
│   ├── RankerTests.cpp
│
├── .gitignore
├── benchmark.md
├── CMakeLists.txt
├── LICENSE
└── README.md
```

---

## 📂 Repository Overview

| Directory | Purpose |
|-----------|---------|
| `data/` | Sample documents used for indexing and search |
| `docs/` | Design documentation and algorithm explanations |
| `images/` | Architecture diagram and demo screenshots |
| `include/` | Header files for all modules |
| `src/` | Source code implementation |
| `tests/` | Unit tests and testing utilities |

---

# ⚙️ Build

## Using CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

---

## Using g++

```bash
g++ src/*.cpp -Iinclude -std=c++17 -o RapidSearch
```

---

# ▶️ Run

```bash
./RapidSearch
```

---

# 🔍 Example Queries

### Exact Search

```
apple
```

---

### Prefix Search

```
app
```

---

### Wildcard Search

```
app*
```

```
*ing
```

---

### Phrase Search

```
"machine learning"
```

---

### Boolean Search

```
apple AND banana

apple OR banana

apple NOT banana
```

---

### Fuzzy Search

```
aple

bananna

appel
```

---

# ⚡ Performance

RapidSearch is designed for **low query latency**.

Typical search times on a small document collection:

| Query Type | Average Time |
|------------|-------------:|
| Exact Search | ~300–700 μs |
| Prefix Search | ~300 μs |
| Boolean Search | ~500–800 μs |
| Wildcard Search | ~300–500 μs |
| Fuzzy Search | ~400–1000 μs |
| Phrase Search | ~500–2000 μs |

See **benchmark.md** for detailed benchmark results.

---

# 🧪 Testing

RapidSearch includes lightweight unit tests for core components.

```
tests/

TrieTests.cpp

CacheTests.cpp

RankerTests.cpp
```

These verify:

- Trie insertion and lookup
- Prefix search
- LRU cache eviction
- Cache hit/miss behavior
- Ranking correctness

---

# 💡 Design Highlights

- Modular object-oriented architecture
- Low-latency query execution
- Efficient memory usage
- Persistent index serialization
- Query caching using LRU
- Multithreaded indexing
- Easy to extend with new ranking algorithms

---

# 🚀 Future Improvements

- BM25 Ranking
- Positional Inverted Index
- Incremental Index Updates
- Compressed Inverted Index
- Unicode & Multilingual Support
- REST API
- Web-based Search UI
- Distributed Indexing

---

# 📚 Concepts Demonstrated

- Information Retrieval
- Search Engine Design
- Modern C++17
- STL
- Hash Maps
- Trie
- Dynamic Programming
- Edit Distance
- Ranking Algorithms
- Caching
- Multithreading
- Object-Oriented Design

---

# 👨‍💻 Author

**Matheswaran S**

Computer Science Engineering Student

Interested in:

- High Performance Systems
- Algorithms
- Search Engines
- Quantitative Development
- Backend Engineering

---

# 📄 License

This project is licensed under the **MIT License**.

---

# ⭐ If you like this project

If this project helped you or you found it interesting, consider giving it a ⭐ on GitHub.

It helps others discover the project and motivates future improvements.