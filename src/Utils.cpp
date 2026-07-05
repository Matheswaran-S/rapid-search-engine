#include "../include/Utils.h"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace std;

string Utils::toLower(string text)
{
    transform(text.begin(),
              text.end(),
              text.begin(),
              ::tolower);

    return text;
}

vector<string> Utils::tokenize(const string& text)
{
    string cleaned;

    for(char c : text)
    {
        if(isalpha(c) || isdigit(c))
            cleaned += tolower(c);
        else
            cleaned += ' ';
    }

    stringstream ss(cleaned);

    vector<string> words;

    string word;

    while(ss >> word)
        words.push_back(word);

    return words;
}