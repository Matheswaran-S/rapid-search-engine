#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>

#include "Document.h"

class InvertedIndex {

private:

    std::unordered_map<
        std::string,
        std::unordered_set<int>
    > index;

public:

    void buildIndex(const std::vector<Document>& docs);

    std::vector<int> search(
        const std::string& word
    ) const;

    void printIndex() const;
};

#endif