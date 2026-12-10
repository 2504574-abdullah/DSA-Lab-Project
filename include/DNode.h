
#ifndef DNODE_H
#define DNODE_H

template <typename T>
class DNode {
public:
    T data;
    DNode<T>* prev;
    DNode<T>* next;

    DNode(const T& value) {
        data = value;
        prev = nullptr;
        next = nullptr;
    }
};

#endif
