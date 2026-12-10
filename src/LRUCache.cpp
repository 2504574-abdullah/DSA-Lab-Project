
#include "LRUCache.h"

LRUCache::LRUCache(int maxCapacity)
    : capacity(maxCapacity > 0 ? maxCapacity : 1) {
}

LRUCache::~LRUCache() {
    clear();
}

bool LRUCache::get(const std::string& key, std::string& result) {
    DNode<CacheEntry>** nodePointer = cacheMap.get(key);

    if (nodePointer == nullptr) {
        return false;
    }

    DNode<CacheEntry>* node = *nodePointer;

    result = node->data.getValue();

    cacheList.moveToFront(node);

    return true;
}

void LRUCache::put(const std::string& key, const std::string& value) {
    DNode<CacheEntry>** nodePointer = cacheMap.get(key);

    if (nodePointer != nullptr) {
        DNode<CacheEntry>* node = *nodePointer;

        node->data.setValue(value);
        cacheList.moveToFront(node);

        return;
    }

    if (cacheList.size() >= capacity) {
        CacheEntry removedEntry = cacheList.popBack();

        cacheMap.remove(removedEntry.getKey());
    }

    CacheEntry newEntry(key, value);

    cacheList.pushFront(newEntry);

    cacheMap.put(key, cacheList.getHead());
}

void LRUCache::clear() {
    cacheMap.clear();
    cacheList.clear();
}

int LRUCache::size() const {
    return cacheList.size();
}

bool LRUCache::isEmpty() const {
    return cacheList.isEmpty();
}
