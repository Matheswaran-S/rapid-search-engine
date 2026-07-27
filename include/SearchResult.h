#ifndef SEARCH_RESULT_H
#define SEARCH_RESULT_H

struct SearchResult
{
    int documentId;
    double score;

    SearchResult(
        int id = 0,
        double s = 0.0
    )
        : documentId(id),
          score(s)
    {
    }
};

#endif