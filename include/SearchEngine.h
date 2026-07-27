#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <vector>
#include <string>

#include "Document.h"
#include "InvertedIndex.h"
#include "Trie.h"
#include "LRUCache.h"
#include "Ranker.h"
#include "FuzzySearch.h"

class SearchEngine {

private:

    std::vector<Document> documents;

    InvertedIndex index;

    Trie trie;

    LRUCache cache;

    Ranker ranker;
    
    FuzzySearch fuzzySearch;

public:

    void loadDocuments(const std::string& folder);

    void build();

    void search(const std::string& query);

    void showSuggestions(
        const std::string& prefix
    );

    void printIndex() const;

    void printCacheStats() const;
};

#endif