

#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include "DNode.h"

template <typename T>
class DoublyLinkedList {
private:
    DNode<T>* head;
    DNode<T>* tail;
    int count;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~DoublyLinkedList() {
        clear();
    }

    // Prevent shallow copying
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    DNode<T>* getHead() const {
        return head;
    }

    DNode<T>* getTail() const {
        return tail;
    }

    void pushFront(const T& value) {
        DNode<T>* newNode = new DNode<T>(value);

        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }

        count++;
    }

    void pushBack(const T& value) {
        DNode<T>* newNode = new DNode<T>(value);

        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        count++;
    }

    T popFront() {
        if (isEmpty()) {
            return T();
        }

        T value = head->data;
        DNode<T>* temp = head;

        head = head->next;

        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }

        delete temp;
        count--;

        return value;
    }

    T popBack() {
        if (isEmpty()) {
            return T();
        }

        T value = tail->data;
        DNode<T>* temp = tail;

        tail = tail->prev;

        if (tail != nullptr) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }

        delete temp;
        count--;

        return value;
    }

    void remove(DNode<T>* node) {
        if (node == nullptr) {
            return;
        }

        if (node == head) {
            head = node->next;
        } else {
            node->prev->next = node->next;
        }

        if (node == tail) {
            tail = node->prev;
        } else {
            node->next->prev = node->prev;
        }

        delete node;
        count--;
    }

    void moveToFront(DNode<T>* node) {
        if (node == nullptr || node == head) {
            return;
        }

        if (node == tail) {
            tail = node->prev;
            tail->next = nullptr;
        } else {
            node->prev->next = node->next;
            node->next->prev = node->prev;
        }

        node->prev = nullptr;
        node->next = head;
        head->prev = node;
        head = node;
    }

    void clear() {
        while (head != nullptr) {
            DNode<T>* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        count = 0;
    }
};

#endif
