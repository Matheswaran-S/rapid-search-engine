#include "../include/Trie.h"

#include <cctype>

Trie::Trie()
{
    root = new TrieNode();
}

Trie::~Trie()
{
    deleteTrie(root);
}

void Trie::deleteTrie(TrieNode* node)
{
    if(node == nullptr)
        return;

    for(auto& child : node->children)
    {
        deleteTrie(child.second);
    }

    delete node;
}

void Trie::insert(const std::string& word)
{
    TrieNode* current = root;

    for(char ch : word)
    {
        ch = std::tolower(static_cast<unsigned char>(ch));

        if(current->children.find(ch) == current->children.end())
        {
            current->children[ch] = new TrieNode();
        }

        current = current->children[ch];
    }

    current->isEnd = true;
}

bool Trie::search(const std::string& word) const
{
    TrieNode* current = root;

    for(char ch : word)
    {
        ch = std::tolower(static_cast<unsigned char>(ch));

        auto it = current->children.find(ch);

        if(it == current->children.end())
            return false;

        current = it->second;
    }

    return current->isEnd;
}

void Trie::collectWords(
    TrieNode* node,
    std::string currentWord,
    std::vector<std::string>& result
) const
{
    if(node == nullptr)
        return;

    if(node->isEnd)
    {
        result.push_back(currentWord);
    }

    for(const auto& child : node->children)
    {
        collectWords(
            child.second,
            currentWord + child.first,
            result
        );
    }
}

std::vector<std::string> Trie::startsWith(
    const std::string& prefix
) const
{
    TrieNode* current = root;

    std::string lowerPrefix;

    for(char ch : prefix)
    {
        ch = std::tolower(static_cast<unsigned char>(ch));

        lowerPrefix += ch;

        auto it = current->children.find(ch);

        if(it == current->children.end())
        {
            return {};
        }

        current = it->second;
    }

    std::vector<std::string> result;

    collectWords(
        current,
        lowerPrefix,
        result
    );

    return result;
}

std::vector<std::string> Trie::getCandidates(
    const std::string& query
) const
{
    if(query.empty())
        return {};

    // Try first 3 characters
    if(query.size() >= 3)
    {
        auto words = startsWith(query.substr(0, 3));

        if(!words.empty())
            return words;
    }

    // Try first 2 characters
    if(query.size() >= 2)
    {
        auto words = startsWith(query.substr(0, 2));

        if(!words.empty())
            return words;
    }

    // Try first character
    auto words = startsWith(query.substr(0, 1));

    if(!words.empty())
        return words;

    // Fallback
    return getAllWords();
}

std::vector<std::string> Trie::getAllWords() const
{
    std::vector<std::string> result;

    collectWords(
        root,
        "",
        result
    );

    return result;
}

std::vector<std::string> Trie::endsWith(
    const std::string& suffix
) const
{
    std::vector<std::string> allWords =
        getAllWords();

    std::vector<std::string> result;

    for(const auto& word : allWords)
    {
        if(word.size() < suffix.size())
            continue;

        if(word.compare(
                word.size() - suffix.size(),
                suffix.size(),
                suffix
           ) == 0)
        {
            result.push_back(word);
        }
    }

    return result;
}