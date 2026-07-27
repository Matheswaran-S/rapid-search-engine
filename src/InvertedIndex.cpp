#include "../include/InvertedIndex.h"
#include "../include/Utils.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <cmath>

using namespace std;
std::mutex indexMutex;

void buildPartialIndex(
    const std::vector<Document>& docs,
    int start,
    int end,
    std::unordered_map<
        std::string,
        std::unordered_map<int,int>
    >& localIndex,
    Trie& localTrie
)
{
    for(int i = start; i < end; i++)
    {
        std::vector<std::string> words =
            Utils::tokenize(docs[i].content);

        for(const auto& word : words)
        {
            localIndex[word][docs[i].id]++;

            localTrie.insert(word);
        }
    }
}

void InvertedIndex::buildIndex(
    const std::vector<Document>& docs,
    Trie& trie
)
{
    index.clear();

    int n = docs.size();

    if(n == 0)
        return;

    int threads = 4;

    int chunk = (n + threads - 1) / threads;

    std::vector<std::thread> workers;

    for(int i = 0; i < threads; i++)
    {
        int start = i * chunk;
        int end = std::min(start + chunk, n);

        if(start >= n)
            break;

        workers.emplace_back(
            buildPartialIndex,
            std::cref(docs),
            start,
            end,
            std::ref(index),
            std::ref(trie)
        );
    }

    for(auto& worker : workers)
    {
        worker.join();
    }
}

unordered_map<int,int> InvertedIndex::search(
    const string& word
) const
{
    string key = Utils::toLower(word);

    auto it = index.find(key);

    if(it == index.end())
        return {};

    return it->second;
}

unordered_map<int,int> InvertedIndex::searchAND(
    const string& word1,
    const string& word2
) const
{
    unordered_map<int,int> result;

    auto first = search(word1);
    auto second = search(word2);

    for(const auto& entry : first)
    {
        auto it = second.find(entry.first);

        if(it != second.end())
        {
            result[entry.first] =
                entry.second + it->second;
        }
    }

    return result;
}

unordered_map<int,int> InvertedIndex::searchOR(
    const string& word1,
    const string& word2
) const
{
    unordered_map<int,int> result;

    auto first = search(word1);
    auto second = search(word2);

    for(const auto& entry : first)
    {
        result[entry.first] += entry.second;
    }

    for(const auto& entry : second)
    {
        result[entry.first] += entry.second;
    }

    return result;
}

unordered_map<int,int> InvertedIndex::searchNOT(
    const string& word1,
    const string& word2
) const
{
    unordered_map<int,int> result;

    auto first = search(word1);
    auto second = search(word2);

    for(const auto& entry : first)
    {
        if(second.find(entry.first) == second.end())
        {
            result[entry.first] = entry.second;
        }
    }

    return result;
}

std::unordered_map<int,double> InvertedIndex::searchPhrase(
    const std::string& phrase,
    const std::vector<Document>& docs
) const
{
    std::unordered_map<int,double> result;

    std::string lowerPhrase = Utils::toLower(phrase);

    for(const auto& doc : docs)
    {
        std::string content = Utils::toLower(doc.content);

        if(content.find(lowerPhrase) != std::string::npos)
        {
            result[doc.id] = 1.0;
        }
    }

    return result;
}

void InvertedIndex::saveIndex(
    const std::string& filename
) const
{
    std::ofstream out(filename);

    if(!out)
        return;

    for(const auto& wordEntry : index)
    {
        out << wordEntry.first;

        for(const auto& docEntry : wordEntry.second)
        {
            out << ' '
                << docEntry.first
                << ':'
                << docEntry.second;
        }

        out << '\n';
    }

    out.close();
}

void InvertedIndex::loadIndex(
    const std::string& filename,
    Trie& trie
)
{
    index.clear();

    std::ifstream in(filename);

    if(!in)
        return;

    std::string line;

    // ↓↓↓ Replace this entire while loop ↓↓↓
    while(std::getline(in, line))
    {
        std::stringstream ss(line);

        std::string word;
        ss >> word;

        trie.insert(word);

        std::string posting;

        while(ss >> posting)
        {
            size_t pos = posting.find(':');

            if(pos == std::string::npos)
                continue;

            int docId = std::stoi(posting.substr(0, pos));
            int freq  = std::stoi(posting.substr(pos + 1));

            index[word][docId] = freq;
        }
    }
    // ↑↑↑ End of replacement ↑↑↑

    in.close();
}

double InvertedIndex::computeIDF(
    const std::string& word
) const
{
    auto it = index.find(word);

    if(it == index.end())
        return 0.0;

    // Number of documents containing the word
    int df = it->second.size();

    // Total number of documents
    int N = 0;

    for(const auto& entry : index)
    {
        for(const auto& doc : entry.second)
            N = std::max(N, doc.first + 1);
    }

    if(df == 0 || N == 0)
        return 0.0;

    return std::log10(
        (double)N / df
    );
}

void InvertedIndex::printIndex() const
{
    for(const auto& entry : index)
    {
        cout << entry.first << " : ";

        for(const auto& doc : entry.second)
        {
            cout << "("
                 << doc.first
                 << ", "
                 << doc.second
                 << ") ";
        }

        cout << endl;
    }
}