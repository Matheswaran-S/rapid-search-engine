#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <string>
#include <vector>
#include <list>
#include <unordered_map>

class LRUCache {

private:

    using CacheNode =
        std::pair<std::string, std::vector<int>>;

    size_t capacity;

    std::list<CacheNode> cacheList;

    std::unordered_map<
        std::string,
        std::list<CacheNode>::iterator
    > cacheMap;

    size_t cacheHits;
    size_t cacheMisses;

public:

    explicit LRUCache(size_t cap = 100);

    bool exists(const std::string& key);

    std::vector<int> get(const std::string& key);

    void put(
        const std::string& key,
        const std::vector<int>& value
    );

    void printStats() const;

    void clear();

    size_t size() const;
};

#endif