# RapidSearch Design Document

## Overview

RapidSearch is a lightweight in-memory search engine implemented in Modern C++17. It is designed to provide low-latency search through efficient indexing, ranking, and caching techniques.

The system follows a modular architecture, allowing each component to perform a single responsibility while remaining loosely coupled.

---

## System Architecture

The search engine consists of the following core modules:

- Document Loader
- Search Engine
- Trie
- Inverted Index
- TF-IDF Ranker
- LRU Cache
- Fuzzy Search
- Persistent Storage

---

## Index Construction

1. Load all documents from the data directory.
2. Tokenize and normalize the text.
3. Build the Trie for prefix lookup.
4. Build the Inverted Index.
5. Persist the generated index to disk.

The indexing process is parallelized using multiple threads to improve construction time.

---

## Query Processing

When a user submits a query:

1. Check the LRU cache.
2. Parse and normalize the query.
3. Perform the appropriate search:
   - Exact Search
   - Boolean Search
   - Phrase Search
   - Prefix Search
   - Wildcard Search
   - Fuzzy Search
4. Rank matching documents using TF-IDF.
5. Return the ranked search results.

---

## Design Goals

- Low query latency
- Fast index construction
- Modular architecture
- Efficient memory usage
- Easy extensibility
- Persistent indexing

---

## Future Improvements

- BM25 Ranking
- Compressed Inverted Index
- Incremental Index Updates
- Distributed Indexing
- Lock-Free Data Structures

---

*This document is part of the RapidSearch project and will be updated as new features are added.*