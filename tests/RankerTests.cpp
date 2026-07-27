#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

#include "../include/Ranker.h"

using namespace std;

int main()
{
    Ranker ranker;

    unordered_map<int,double> scores;

    scores[0] = 3.5;
    scores[1] = 7.2;
    scores[2] = 1.4;
    scores[3] = 5.0;

    vector<int> ranked = ranker.rank(scores);

    assert(ranked.size() == 4);

    // Highest score first
    assert(ranked[0] == 1);

    // Second highest
    assert(ranked[1] == 3);

    // Third
    assert(ranked[2] == 0);

    // Lowest
    assert(ranked[3] == 2);

    cout << "All Ranker tests passed!\n";

    return 0;
}