#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <unordered_map>
#include <vector>
#include <string>

#include "Document.h"
#include "Trie.h"

class InvertedIndex {

private:

    std::unordered_map<
        std::string,
        std::unordered_map<int,int>
    > index;

public:

    void buildIndex(
        const std::vector<Document>& docs,
        Trie& trie
    );

    std::unordered_map<int,int> search(
        const std::string& word
    ) const;

    std::unordered_map<int,int> searchAND(
        const std::string& word1,
        const std::string& word2
    ) const;

    std::unordered_map<int,int> searchOR(
        const std::string& word1,
        const std::string& word2
    ) const;

    std::unordered_map<int,int> searchNOT(
        const std::string& word1,
        const std::string& word2
    ) const;
    
    std::unordered_map<int,double> searchPhrase(
        const std::string& phrase,
        const std::vector<Document>& docs
    ) const;

    void saveIndex(
        const std::string& filename
    ) const;

    void loadIndex(
        const std::string& filename,
        Trie& trie
    );
    
    double computeIDF(
        const std::string& word
    ) const;
    
	void printIndex() const;
};

#endif