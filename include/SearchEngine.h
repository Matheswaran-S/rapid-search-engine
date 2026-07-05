#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <vector>
#include <string>

#include "Document.h"
#include "InvertedIndex.h"

class SearchEngine {

private:

    std::vector<Document> documents;
    InvertedIndex index;

public:

    void loadDocuments(const std::string& folder);

    void build();

    void search(const std::string& word) const;

    void printIndex() const;
};

#endif