

#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <string>
#include "CacheEntry.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"

class LRUCache {
private:
    int capacity;

    DoublyLinkedList<CacheEntry> cacheList;

    HashTable<std::string, DNode<CacheEntry>*> cacheMap;

public:
    LRUCache(int maxCapacity = 5);

    ~LRUCache();

    bool get(const std::string& key, std::string& result);

    void put(const std::string& key, const std::string& value);

    void clear();

    int size() const;

    bool isEmpty() const;
};

#endif
