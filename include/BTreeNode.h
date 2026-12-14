#ifndef BTREE_NODE_H
#define BTREE_NODE_H

template <typename K, typename V>
class BTreeNode {
public:
    K* keys;
    V* values;
    BTreeNode<K, V>** children;
    int keyCount;
    bool isLeaf;
    int degree;

    BTreeNode(int minimumDegree, bool leaf)
        : keyCount(0), isLeaf(leaf), degree(minimumDegree) {
        keys = new K[2 * degree - 1];
        values = new V[2 * degree - 1];
        children = new BTreeNode<K, V>*[2 * degree];
        for (int i = 0; i < 2 * degree; i++) children[i] = nullptr;
    }

    ~BTreeNode() {
        for (int i = 0; i < 2 * degree; i++) delete children[i];
        delete[] children;
        delete[] keys;
        delete[] values;
    }

    int findKeyIndex(const K& key) const {
        int i = 0;
        while (i < keyCount && keys[i] < key) i++;
        return i;
    }

    bool isFull() const { return keyCount == 2 * degree - 1; }
};

#endif
