# Algorithms and Data Structures

RapidSearch combines multiple classical information retrieval techniques to provide efficient search functionality.

---

## Trie

The Trie stores all indexed words and supports:

- Prefix Search
- Autocomplete
- Wildcard Search (prefix-based)

Time Complexity

| Operation | Complexity |
|-----------|------------|
| Insert | O(L) |
| Search | O(L) |
| Prefix Search | O(L) |

where L is the length of the word.

---

## Inverted Index

The Inverted Index maps each word to the documents in which it appears.

Example

apple

→

doc1 : 3

doc2 : 1

doc3 : 1

Average Complexity

| Operation | Complexity |
|-----------|------------|
| Lookup | O(1) |

using unordered_map.

---

## TF-IDF Ranking

Documents are ranked using a TF-IDF inspired scoring function.

TF (Term Frequency)

Measures how frequently a term appears in a document.

IDF (Inverse Document Frequency)

Measures how unique a word is across the document collection.

Higher scores indicate greater relevance.

---

## LRU Cache

Recently executed queries are stored using a Least Recently Used (LRU) cache.

This significantly reduces response time for repeated queries.

Average Complexity

| Operation | Complexity |
|-----------|------------|
| Get | O(1) |
| Put | O(1) |

---

## Fuzzy Search

Misspelled words are corrected using Levenshtein Edit Distance.

Example

aple

↓

apple

The search is restricted to Trie-generated candidates to improve efficiency.

---

## Parallel Index Construction

Document indexing is parallelized using std::thread.

Each worker processes a subset of the documents before merging the generated posting lists.

---

## Overall Complexity

| Operation | Complexity |
|-----------|------------|
| Index Construction | O(N × L) |
| Exact Search | O(1) Average |
| Prefix Search | O(L) |
| Wildcard Search | O(L + K) |
| Boolean Search | O(A + B) |
| Phrase Search | O(T) |
| Cache Lookup | O(1) |

where

- N = number of words
- L = average word length
- K = number of matching prefixes
- T = number of query terms

---

*This document is part of the RapidSearch project and will be updated as new features are added.*