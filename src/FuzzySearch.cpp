#include "../include/FuzzySearch.h"

#include <algorithm>
#include <vector>
#include <cstdlib>

using namespace std;

int FuzzySearch::editDistance(
    const string& a,
    const string& b
) const
{
    int n = a.size();
    int m = b.size();

    vector<vector<int>> dp(
        n + 1,
        vector<int>(m + 1)
    );

    for(int i = 0; i <= n; i++)
        dp[i][0] = i;

    for(int j = 0; j <= m; j++)
        dp[0][j] = j;

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            if(a[i - 1] == b[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else
            {
                dp[i][j] = 1 + min(
                    {
                        dp[i - 1][j],      // delete
                        dp[i][j - 1],      // insert
                        dp[i - 1][j - 1]   // replace
                    }
                );
            }
        }
    }

    return dp[n][m];
}

vector<string> FuzzySearch::suggest(
    const string& query,
    const vector<string>& dictionary,
    int maxSuggestions,
    int maxDistance
) const
{
    vector<pair<int,string>> candidates;

    // Dynamic threshold
    if(query.size() <= 5)
        maxDistance = 2;
    else if(query.size() <= 8)
        maxDistance = 3;
    else
        maxDistance = 4;

    for(const auto& word : dictionary)
    {
        // Ignore words with huge length difference
        if(abs((int)word.size() - (int)query.size()) > maxDistance)
            continue;

        int dist = editDistance(query, word);

        if(dist <= maxDistance)
        {
            candidates.push_back({dist, word});
        }
    }

    sort(candidates.begin(), candidates.end());

    vector<string> result;

    for(const auto& candidate : candidates)
    {
        result.push_back(candidate.second);

        if(result.size() == maxSuggestions)
            break;
    }

    return result;
}