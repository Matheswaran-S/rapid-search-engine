#ifndef RANKER_H
#define RANKER_H

#include <string>
#include <vector>
#include <unordered_map>

class Ranker {

public:

    std::vector<int> rank(
        const std::unordered_map<int,double>& scores
    ) const;
};

#endif