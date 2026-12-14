#ifndef BTREE_H
#define BTREE_H

#include "BTreeNode.h"

template <typename K, typename V>
class BTree {
private:
    BTreeNode<K, V>* root;
    int minimumDegree;
    int keyCount;

    void splitChild(BTreeNode<K, V>* parent, int index) {
        BTreeNode<K, V>* full = parent->children[index];
        BTreeNode<K, V>* right = new BTreeNode<K, V>(minimumDegree, full->isLeaf);
        right->keyCount = minimumDegree - 1;

        for (int j = 0; j < minimumDegree - 1; j++) {
            right->keys[j] = full->keys[j + minimumDegree];
            right->values[j] = full->values[j + minimumDegree];
        }
        if (!full->isLeaf) {
            for (int j = 0; j < minimumDegree; j++) {
                right->children[j] = full->children[j + minimumDegree];
                full->children[j + minimumDegree] = nullptr;
            }
        }
        full->keyCount = minimumDegree - 1;

        for (int j = parent->keyCount; j >= index + 1; j--)
            parent->children[j + 1] = parent->children[j];
        parent->children[index + 1] = right;

        for (int j = parent->keyCount - 1; j >= index; j--) {
            parent->keys[j + 1] = parent->keys[j];
            parent->values[j + 1] = parent->values[j];
        }
        parent->keys[index] = full->keys[minimumDegree - 1];
        parent->values[index] = full->values[minimumDegree - 1];
        parent->keyCount++;
    }

    void insertNonFull(BTreeNode<K, V>* node, const K& key, const V& value) {
        int i = node->keyCount - 1;
        if (node->isLeaf) {
            while (i >= 0 && key < node->keys[i]) {
                node->keys[i + 1] = node->keys[i];
                node->values[i + 1] = node->values[i];
                i--;
            }
            node->keys[i + 1] = key;
            node->values[i + 1] = value;
            node->keyCount++;
        } else {
            while (i >= 0 && key < node->keys[i]) i--;
            i++;
            if (node->children[i]->isFull()) {
                splitChild(node, i);
                if (key > node->keys[i]) i++;
                else if (key == node->keys[i]) {
                    node->values[i] = value;
                    return;
                }
            }
            insertNonFull(node->children[i], key, value);
        }
    }

    void removeFromLeaf(BTreeNode<K, V>* node, int index) {
        for (int i = index + 1; i < node->keyCount; i++) {
            node->keys[i - 1] = node->keys[i];
            node->values[i - 1] = node->values[i];
        }
        node->keyCount--;
    }

    void borrowFromPrevious(BTreeNode<K, V>* node, int index) {
        BTreeNode<K, V>* child = node->children[index];
        BTreeNode<K, V>* sibling = node->children[index - 1];
        for (int i = child->keyCount - 1; i >= 0; i--) {
            child->keys[i + 1] = child->keys[i];
            child->values[i + 1] = child->values[i];
        }
        if (!child->isLeaf) {
            for (int i = child->keyCount; i >= 0; i--)
                child->children[i + 1] = child->children[i];
            child->children[0] = sibling->children[sibling->keyCount];
            sibling->children[sibling->keyCount] = nullptr;
        }
        child->keys[0] = node->keys[index - 1];
        child->values[0] = node->values[index - 1];
        node->keys[index - 1] = sibling->keys[sibling->keyCount - 1];
        node->values[index - 1] = sibling->values[sibling->keyCount - 1];
        child->keyCount++;
        sibling->keyCount--;
    }

    void borrowFromNext(BTreeNode<K, V>* node, int index) {
        BTreeNode<K, V>* child = node->children[index];
        BTreeNode<K, V>* sibling = node->children[index + 1];
        child->keys[child->keyCount] = node->keys[index];
        child->values[child->keyCount] = node->values[index];
        if (!child->isLeaf) {
            child->children[child->keyCount + 1] = sibling->children[0];
            for (int i = 1; i <= sibling->keyCount; i++)
                sibling->children[i - 1] = sibling->children[i];
            sibling->children[sibling->keyCount] = nullptr;
        }
        node->keys[index] = sibling->keys[0];
        node->values[index] = sibling->values[0];
        for (int i = 1; i < sibling->keyCount; i++) {
            sibling->keys[i - 1] = sibling->keys[i];
            sibling->values[i - 1] = sibling->values[i];
        }
        child->keyCount++;
        sibling->keyCount--;
    }

    void mergeChildren(BTreeNode<K, V>* node, int index) {
        BTreeNode<K, V>* child = node->children[index];
        BTreeNode<K, V>* sibling = node->children[index + 1];
        child->keys[minimumDegree - 1] = node->keys[index];
        child->values[minimumDegree - 1] = node->values[index];
        for (int i = 0; i < sibling->keyCount; i++) {
            child->keys[i + minimumDegree] = sibling->keys[i];
            child->values[i + minimumDegree] = sibling->values[i];
        }
        if (!child->isLeaf) {
            for (int i = 0; i <= sibling->keyCount; i++) {
                child->children[i + minimumDegree] = sibling->children[i];
                sibling->children[i] = nullptr;
            }
        }
        child->keyCount += sibling->keyCount + 1;
        for (int i = index + 1; i < node->keyCount; i++) {
            node->keys[i - 1] = node->keys[i];
            node->values[i - 1] = node->values[i];
        }
        for (int i = index + 2; i <= node->keyCount; i++)
            node->children[i - 1] = node->children[i];
        node->children[node->keyCount] = nullptr;
        node->keyCount--;
        sibling->keyCount = 0;
        delete sibling;
    }

    void fillChild(BTreeNode<K, V>* node, int index) {
        if (index > 0 && node->children[index - 1]->keyCount >= minimumDegree)
            borrowFromPrevious(node, index);
        else if (index < node->keyCount && node->children[index + 1]->keyCount >= minimumDegree)
            borrowFromNext(node, index);
        else if (index < node->keyCount)
            mergeChildren(node, index);
        else
            mergeChildren(node, index - 1);
    }

    K predecessor(BTreeNode<K, V>* node) const {
        while (!node->isLeaf) node = node->children[node->keyCount];
        return node->keys[node->keyCount - 1];
    }

    K successor(BTreeNode<K, V>* node) const {
        while (!node->isLeaf) node = node->children[0];
        return node->keys[0];
    }

    bool removeKey(BTreeNode<K, V>* node, const K& key) {
        int index = node->findKeyIndex(key);
        if (index < node->keyCount && node->keys[index] == key) {
            if (node->isLeaf) {
                removeFromLeaf(node, index);
            } else if (node->children[index]->keyCount >= minimumDegree) {
                K pred = predecessor(node->children[index]);
                V* oldValue = search(pred);
                V replacement = oldValue ? *oldValue : V();
                node->keys[index] = pred;
                node->values[index] = replacement;
                removeKey(node->children[index], pred);
            } else if (node->children[index + 1]->keyCount >= minimumDegree) {
                K succ = successor(node->children[index + 1]);
                V* oldValue = search(succ);
                V replacement = oldValue ? *oldValue : V();
                node->keys[index] = succ;
                node->values[index] = replacement;
                removeKey(node->children[index + 1], succ);
            } else {
                mergeChildren(node, index);
                removeKey(node->children[index], key);
            }
            return true;
        }
        if (node->isLeaf) return false;
        bool wasLast = (index == node->keyCount);
        if (node->children[index]->keyCount < minimumDegree) fillChild(node, index);
        if (wasLast && index > node->keyCount)
            return removeKey(node->children[index - 1], key);
        return removeKey(node->children[index], key);
    }

    int collectRange(BTreeNode<K, V>* node, const K& low, const K& high,
                     V** output, int capacity) const {
        if (!node) return 0;
        int found = 0;
        int i = 0;
        for (i = 0; i < node->keyCount; i++) {
            if (!node->isLeaf && node->keys[i] >= low)
                found += collectRange(node->children[i], low, high, output ? output + found : nullptr,
                                      output ? capacity - found : 0);
            if (node->keys[i] >= low && node->keys[i] <= high) {
                if (output && found < capacity) output[found] = &node->values[i];
                found++;
            }
            if (node->keys[i] > high) break;
        }
        if (!node->isLeaf && i == node->keyCount)
            found += collectRange(node->children[i], low, high, output ? output + found : nullptr,
                                  output ? capacity - found : 0);
        return found;
    }

    void countKeys(BTreeNode<K, V>* node, int& count) const {
        if (!node) return;
        count += node->keyCount;
        if (!node->isLeaf)
            for (int i = 0; i <= node->keyCount; i++) countKeys(node->children[i], count);
    }

public:
    explicit BTree(int degree = 3) : root(nullptr), minimumDegree(degree < 2 ? 2 : degree), keyCount(0) {}
    ~BTree() { clear(); }
    BTree(const BTree&) = delete;
    BTree& operator=(const BTree&) = delete;

    V* search(const K& key) const {
        BTreeNode<K, V>* current = root;
        while (current) {
            int i = current->findKeyIndex(key);
            if (i < current->keyCount && current->keys[i] == key)
                return &current->values[i];
            if (current->isLeaf) return nullptr;
            current = current->children[i];
        }
        return nullptr;
    }

    bool contains(const K& key) const { return search(key) != nullptr; }

    bool insert(const K& key, const V& value) {
        V* existing = search(key);
        if (existing) { *existing = value; return false; }
        if (!root) {
            root = new BTreeNode<K, V>(minimumDegree, true);
            root->keys[0] = key;
            root->values[0] = value;
            root->keyCount = 1;
            keyCount++;
            return true;
        }
        if (root->isFull()) {
            BTreeNode<K, V>* newRoot = new BTreeNode<K, V>(minimumDegree, false);
            newRoot->children[0] = root;
            root = newRoot;
            splitChild(root, 0);
        }
        insertNonFull(root, key, value);
        keyCount++;
        return true;
    }

    bool remove(const K& key) {
        if (!root || !contains(key)) return false;
        removeKey(root, key);
        keyCount--;
        if (root->keyCount == 0) {
            BTreeNode<K, V>* oldRoot = root;
            if (root->isLeaf) root = nullptr;
            else {
                root = root->children[0];
                oldRoot->children[0] = nullptr;
            }
            delete oldRoot;
        }
        return true;
    }

    int rangeSearch(const K& low, const K& high, V** output, int capacity) const {
        if (!root || high < low) return 0;
        return collectRange(root, low, high, output, capacity);
    }
    int rangeSearch(const K& low, const K& high) const {
        return rangeSearch(low, high, nullptr, 0);
    }
    int size() const { return keyCount; }
    void clear() { delete root; root = nullptr; keyCount = 0; }
};

#endif
