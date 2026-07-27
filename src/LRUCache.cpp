#include "../include/LRUCache.h"

#include <iostream>

using namespace std;

LRUCache::LRUCache(size_t cap)
    : capacity(cap),
      cacheHits(0),
      cacheMisses(0)
{
}
bool LRUCache::exists(const string& key)
{
    auto it = cacheMap.find(key);

    if(it == cacheMap.end())
    {
        cacheMisses++;
        return false;
    }

    return true;
}

vector<int> LRUCache::get(const string& key)
{
    auto it = cacheMap.find(key);

    if(it == cacheMap.end())
    {
        return {};
    }

    cacheHits++;

    // Move accessed node to the front
    cacheList.splice(
        cacheList.begin(),
        cacheList,
        it->second
    );

    return it->second->second;
}

void LRUCache::put(
    const string& key,
    const vector<int>& value
)
{
    auto it = cacheMap.find(key);

    // Update existing entry
    if(it != cacheMap.end())
    {
        it->second->second = value;

        cacheList.splice(
            cacheList.begin(),
            cacheList,
            it->second
        );

        return;
    }

    // Remove least recently used entry
    if(cacheList.size() >= capacity)
    {
        auto last = cacheList.back();

        cacheMap.erase(last.first);

        cacheList.pop_back();
    }

    // Insert new entry
    cacheList.push_front({key, value});

    cacheMap[key] = cacheList.begin();
}

void LRUCache::printStats() const
{
    cout << "\n========== Cache Statistics ==========\n";

    cout << "Capacity     : " << capacity << endl;
    cout << "Current Size : " << cacheList.size() << endl;
    cout << "Cache Hits   : " << cacheHits << endl;
    cout << "Cache Misses : " << cacheMisses << endl;

    double ratio = 0.0;

    if(cacheHits + cacheMisses != 0)
    {
        ratio =
            100.0 * cacheHits /
            (cacheHits + cacheMisses);
    }

    cout << "Hit Ratio    : "
         << ratio
         << "%\n";
}

void LRUCache::clear()
{
    cacheList.clear();
    cacheMap.clear();

    cacheHits = 0;
    cacheMisses = 0;
}

size_t LRUCache::size() const
{
    return cacheList.size();
}