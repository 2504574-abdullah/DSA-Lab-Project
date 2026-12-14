#ifndef HASH_NODE_H
#define HASH_NODE_H

template <typename K, typename V>
class HashNode {
public:
    K key;
    V value;
    HashNode<K, V>* next;
    HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
};

#endif
