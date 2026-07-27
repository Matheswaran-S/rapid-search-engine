#ifndef FUZZY_SEARCH_H
#define FUZZY_SEARCH_H

#include <string>
#include <vector>

class FuzzySearch
{
public:

    int editDistance(
        const std::string& a,
        const std::string& b
    ) const;

    std::vector<std::string> suggest(
        const std::string& query,
        const std::vector<std::string>& dictionary,
        int maxSuggestions = 5,
        int maxDistance = 2
    ) const;
};

#endif