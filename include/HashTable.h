#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
#include "HashNode.h"

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** buckets;
    int capacity;
    int count;
    double maxLoadFactor;

    static int hashValue(const std::string& key, int tableCapacity) {
        unsigned long value = 0;
        for (int i = 0; key[i] != '\0'; i++) value = value * 31 + (unsigned char)key[i];
        return (int)(value % (unsigned long)tableCapacity);
    }
    static int hashValue(int key, int tableCapacity) {
        int value = key % tableCapacity;
        return value < 0 ? value + tableCapacity : value;
    }
    int hashKey(const K& key) const { return hashValue(key, capacity); }

    void rehash() {
        int oldCapacity = capacity;
        HashNode<K, V>** oldBuckets = buckets;
        capacity *= 2;
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
        count = 0;
        for (int i = 0; i < oldCapacity; i++) {
            HashNode<K, V>* current = oldBuckets[i];
            while (current) {
                HashNode<K, V>* next = current->next;
                int index = hashKey(current->key);
                current->next = buckets[index];
                buckets[index] = current;
                count++;
                current = next;
            }
        }
        delete[] oldBuckets;
    }

public:
    explicit HashTable(int initialCapacity = 17, double loadFactor = 0.75)
        : capacity(initialCapacity < 5 ? 5 : initialCapacity), count(0), maxLoadFactor(loadFactor) {
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
    }
    ~HashTable() { clear(); delete[] buckets; }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void put(const K& key, const V& value) {
        int index = hashKey(key);
        HashNode<K, V>* current = buckets[index];
        while (current) {
            if (current->key == key) { current->value = value; return; }
            current = current->next;
        }
        HashNode<K, V>* node = new HashNode<K, V>(key, value);
        node->next = buckets[index];
        buckets[index] = node;
        count++;
        if ((double)count / capacity > maxLoadFactor) rehash();
    }

    V* get(const K& key) const {
        int index = hashKey(key);
        HashNode<K, V>* current = buckets[index];
        while (current) {
            if (current->key == key) return &current->value;
            current = current->next;
        }
        return nullptr;
    }
    bool contains(const K& key) const { return get(key) != nullptr; }

    bool remove(const K& key) {
        int index = hashKey(key);
        HashNode<K, V>* current = buckets[index];
        HashNode<K, V>* previous = nullptr;
        while (current) {
            if (current->key == key) {
                if (previous) previous->next = current->next;
                else buckets[index] = current->next;
                delete current;
                count--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    int size() const { return count; }
    int bucketCount() const { return capacity; }
    HashNode<K, V>* getBucketHead(int index) const {
        if (index < 0 || index >= capacity) return nullptr;
        return buckets[index];
    }
    void clear() {
        for (int i = 0; i < capacity; i++) {
            HashNode<K, V>* current = buckets[i];
            while (current) {
                HashNode<K, V>* next = current->next;
                delete current;
                current = next;
            }
            buckets[i] = nullptr;
        }
        count = 0;
    }
};

#endif
