#include <cassert>
#include <iostream>

#include "../include/LRUCache.h"

using namespace std;

int main()
{
    LRUCache cache(2);

    // Cache should be empty
    assert(!cache.exists("apple"));

    // Insert two keys
    cache.put("apple", {1, 2});
    cache.put("banana", {3});

    assert(cache.exists("apple"));
    assert(cache.exists("banana"));

    // Verify values
    auto apple = cache.get("apple");
    assert(apple.size() == 2);
    assert(apple[0] == 1);
    assert(apple[1] == 2);

    // Touch apple so banana becomes LRU
    cache.get("apple");

    // Insert third key (capacity = 2)
    cache.put("orange", {5});

    // Banana should have been evicted
    assert(!cache.exists("banana"));

    // Apple and Orange should exist
    assert(cache.exists("apple"));
    assert(cache.exists("orange"));

    cout << "All Cache tests passed!\n";

    return 0;
}