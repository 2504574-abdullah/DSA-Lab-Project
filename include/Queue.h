#ifndef QUEUE_H
#define QUEUE_H

template <typename T>
class Queue {
private:
    T* data;
    int frontIndex;
    int rearIndex;
    int count;
    int capacity;

    void resize() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; i++) newData[i] = data[(frontIndex + i) % capacity];
        delete[] data;
        data = newData;
        capacity = newCapacity;
        frontIndex = 0;
        rearIndex = count;
    }

public:
    explicit Queue(int initialCapacity = 10)
        : frontIndex(0), rearIndex(0), count(0), capacity(initialCapacity < 2 ? 2 : initialCapacity) {
        data = new T[capacity];
    }
    ~Queue() { delete[] data; }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& value) {
        if (count == capacity) resize();
        data[rearIndex] = value;
        rearIndex = (rearIndex + 1) % capacity;
        count++;
    }
    T dequeue() {
        if (count == 0) return T();
        T value = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return value;
    }
    T& front() { return data[frontIndex]; }
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    void clear() { frontIndex = rearIndex = count = 0; }
};

#endif
