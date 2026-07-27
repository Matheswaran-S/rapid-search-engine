#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <unordered_map>
#include <vector>

class TrieNode {
public:
    bool isEnd;
    std::unordered_map<char, TrieNode*> children;

    TrieNode() : isEnd(false) {}
};

class Trie {
private:
    TrieNode* root;

    void collectWords(
        TrieNode* node,
        std::string currentWord,
        std::vector<std::string>& result
    ) const;

public:
    Trie();

    ~Trie();

    void insert(const std::string& word);

    bool search(const std::string& word) const;

    std::vector<std::string> startsWith(
        const std::string& prefix
    ) const;
    
    std::vector<std::string> endsWith(
        const std::string& suffix
    ) const;


    std::vector<std::string> getAllWords() const;
    
    std::vector<std::string> getCandidates(
        const std::string& query
    ) const;

private:
    void deleteTrie(TrieNode* node);
};

#endif