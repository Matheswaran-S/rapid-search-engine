#include <cassert>
#include <iostream>

#include "../include/Trie.h"

using namespace std;

int main()
{
    Trie trie;

    trie.insert("apple");
    trie.insert("banana");
    trie.insert("application");

    // Exact search
    assert(trie.search("apple"));
    assert(trie.search("banana"));
    assert(!trie.search("orange"));

    // Case insensitive search
    assert(trie.search("APPLE"));
    assert(trie.search("ApPlE"));

    // Prefix search
    auto words = trie.startsWith("app");

    assert(words.size() == 2);

    cout << "All Trie tests passed!\n";

    return 0;
}