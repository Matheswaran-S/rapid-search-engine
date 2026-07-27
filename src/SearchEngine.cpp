#include "../include/SearchEngine.h"
#include "../include/Utils.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;
namespace fs = std::filesystem;

void SearchEngine::loadDocuments(const string& folder)
{
    documents.clear();

    int id = 0;

    for(const auto& entry : fs::directory_iterator(folder))
    {
        if(!entry.is_regular_file())
            continue;

        ifstream fin(entry.path());

        if(!fin)
            continue;

        stringstream buffer;
        buffer << fin.rdbuf();

        documents.emplace_back(
            id++,
            entry.path().filename().string(),
            buffer.str()
        );
    }
}

void SearchEngine::build()
{
    if(fs::exists("index.txt"))
    {
        cout << "Loading existing index...\n";

        index.loadIndex("index.txt", trie);
    }
    else
    {
        cout << "Building index...\n";

        index.buildIndex(documents, trie);

        index.saveIndex("index.txt");

        cout << "Index saved to index.txt\n";
    }
}

void SearchEngine::showSuggestions(
    const string& query
)
{
    // 1. Prefix suggestions
    vector<string> suggestions =
        trie.startsWith(query);

    if(!suggestions.empty())
    {
        cout << "\nDid you mean:\n\n";

        int cnt = 0;

        for(const auto& word : suggestions)
        {
            cout << "  " << word << '\n';

            if(++cnt == 5)
                break;
        }

        return;
    }

    // 2. Fuzzy suggestions
    vector<string> candidates =
    trie.getCandidates(query);

    suggestions =
    fuzzySearch.suggest(
        query,
        candidates
    );

    if(suggestions.empty())
        return;

    cout << "\nClosest matches:\n\n";

    for(const auto& word : suggestions)
    {
        cout << "  " << word << '\n';
    }
}

void SearchEngine::search(const string& query)
{
    string normalized = Utils::toLower(query);
    
    // ---------- Wildcard Search ----------
if(normalized.size() > 1 && normalized.back() == '*')
{
    std::string prefix = normalized.substr(0, normalized.size() - 1);

    auto words = trie.startsWith(prefix);

    if(words.empty())
    {
        std::cout << "\nNo matching words found.\n";
        return;
    }

    std::cout << "\nMatching words:\n\n";

    for(const auto& word : words)
        std::cout << "  " << word << '\n';

    return;
}

if(normalized.size() > 1 && normalized.front() == '*')
{
    std::string suffix = normalized.substr(1);

    auto words = trie.endsWith(suffix);

    if(words.empty())
    {
        std::cout << "\nNo matching words found.\n";
        return;
    }

    std::cout << "\nMatching words:\n\n";

    for(const auto& word : words)
        std::cout << "  " << word << '\n';

    return;
}

    // ---------- Cache ----------
    if(cache.exists(normalized))
    {
        cout << "\n[Cache Hit]\n";

        vector<int> result = cache.get(normalized);

        if(result.empty())
        {
            cout << "\nNo documents found.\n";
            return;
        }

        cout << "\nFound in:\n\n";

        for(int id : result)
        {
            cout << documents[id].filename << endl;
        }

        return;
    }

    cout << "\n[Cache Miss]\n";

    unordered_map<int,int> frequencies;

    stringstream ss(normalized);

    vector<string> tokens;
    string token;

    while(ss >> token)
        tokens.push_back(token);
    
    // ---------- Phrase Search ----------
if(normalized.size() >= 2 &&
   normalized.front() == '"' &&
   normalized.back() == '"')
{
    std::string phrase =
        normalized.substr(1, normalized.size() - 2);

    auto frequencies =
        index.searchPhrase(phrase, documents);

    if(frequencies.empty())
    {
        std::cout << "\nNo exact phrase found.\n";
        return;
    }

    auto ranked =
        ranker.rank(frequencies);

    std::cout << "\nFound in:\n\n";

    for(int id : ranked)
    {
        std::cout << documents[id].filename
                  << " (Score: "
                  << frequencies[id]
                  << ")\n";
    }

    return;
}

    // ---------------- Single Word ----------------
    if(tokens.size() == 1)
    {
        frequencies = index.search(tokens[0]);
    }

    // ---------------- Default AND ----------------
    else if(tokens.size() == 2)
    {
        frequencies = index.searchAND(tokens[0], tokens[1]);
    }

    // ---------------- Explicit Boolean ----------------
    else if(tokens.size() == 3)
    {
        if(tokens[1] == "and")
            frequencies = index.searchAND(tokens[0], tokens[2]);

        else if(tokens[1] == "or")
            frequencies = index.searchOR(tokens[0], tokens[2]);

        else if(tokens[1] == "not")
            frequencies = index.searchNOT(tokens[0], tokens[2]);
    }

    if(frequencies.empty())
    {
        cache.put(normalized,{});

        cout << "\nNo exact match found.\n";

        if(tokens.size() == 1)
            showSuggestions(tokens[0]);

        return;
    }

    unordered_map<int,double> scores;

    double idf = 1.0;

    // Compute IDF only for single-word queries
    if(tokens.size() == 1)
    {
        idf = index.computeIDF(tokens[0]);
    }

    for(const auto& entry : frequencies)
    {
        scores[entry.first] =
            entry.second * idf;
    }

    vector<int> ranked =
    ranker.rank(scores);
    
    cache.put(normalized, ranked);

    cout << "\nFound in:\n\n";

    for(int id : ranked)
    {
        cout << documents[id].filename
        << " (Score: "
        << scores[id]
        << ")\n";
    }
}

void SearchEngine::printIndex() const
{
    index.printIndex();
}

void SearchEngine::printCacheStats() const
{
    cache.printStats();
}