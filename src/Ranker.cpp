#include "../include/Ranker.h"

#include <algorithm>

using namespace std;

vector<int> Ranker::rank(
    const unordered_map<int,double>& scores
) const
{
    vector<pair<int,double>> docs;

    for(const auto& entry : scores)
        docs.push_back(entry);

    sort(
        docs.begin(),
        docs.end(),
        [](const auto& a,const auto& b)
        {
            return a.second > b.second;
        }
    );

    vector<int> result;

    for(const auto& entry : docs)
        result.push_back(entry.first);

    return result;
}