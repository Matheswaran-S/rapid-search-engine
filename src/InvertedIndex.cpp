#include "../include/InvertedIndex.h"
#include "../include/Utils.h"

#include <iostream>

using namespace std;

void InvertedIndex::buildIndex(const vector<Document>& docs)
{
    index.clear();

    for(const auto& doc : docs)
    {
        vector<string> words =
            Utils::tokenize(doc.content);

        for(const auto& word : words)
        {
            index[word].insert(doc.id);
        }
    }
}

vector<int> InvertedIndex::search(
    const string& word
) const
{
    vector<int> result;

    string key = Utils::toLower(word);

    auto it = index.find(key);

    if(it == index.end())
        return result;

    for(int id : it->second)
        result.push_back(id);

    return result;
}

void InvertedIndex::printIndex() const
{
    for(const auto& entry : index)
    {
        cout << entry.first << " : ";

        for(int id : entry.second)
            cout << id << " ";

        cout << endl;
    }
}