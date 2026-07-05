#include "../include/SearchEngine.h"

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
    index.buildIndex(documents);
}

void SearchEngine::search(const string& word) const
{
    vector<int> result = index.search(word);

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
}

void SearchEngine::printIndex() const
{
    index.printIndex();
}