#include <iostream>
#include <string>
#include <cstdlib>
#include "BTree.h"
#include "HashTable.h"
#include "Queue.h"

int passed = 0;
int failed = 0;
void check(bool condition, const std::string& name) {
    std::cout << (condition ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (condition) passed++; else failed++;
}

int main() {
    BTree<int, int> tree(3);
    for (int i = 1; i <= 1000; i++) tree.insert(i, i * 2);
    check(tree.size() == 1000, "B-tree inserts 1,000 keys");
    int* found = tree.search(500);
    check(found && *found == 1000, "B-tree exact search");
    check(tree.rangeSearch(100, 200) == 101, "B-tree range search");
    bool removed = true;
    for (int i = 1; i <= 1000; i += 2) if (!tree.remove(i)) removed = false;
    check(removed && tree.size() == 500, "B-tree deletes 500 keys");
    check(!tree.contains(501) && tree.contains(502), "B-tree search after deletion");

    HashTable<std::string, int> hash(5);
    for (int i = 0; i < 100; i++) hash.put("key" + std::to_string(i), i);
    check(hash.size() == 100, "Hash table inserts and resizes");
    int* hashValue = hash.get("key77");
    check(hashValue && *hashValue == 77, "Hash table string lookup");
    check(hash.remove("key77") && !hash.contains("key77"), "Hash table deletion");

    Queue<std::string> queue(2);
    queue.enqueue("A"); queue.enqueue("B"); queue.dequeue();
    queue.enqueue("C"); queue.enqueue("D");
    check(queue.size() == 3 && queue.front() == "B", "Queue circular order and resizing");
    check(queue.dequeue() == "B" && queue.dequeue() == "C" && queue.dequeue() == "D", "Queue FIFO order");

    BTree<int, int> randomTree(3);
    int order[300];
    for (int i = 0; i < 300; i++) order[i] = i + 1;
    std::srand(2026);
    for (int i = 299; i > 0; i--) {
        int j = std::rand() % (i + 1);
        int temp = order[i]; order[i] = order[j]; order[j] = temp;
    }
    for (int i = 0; i < 300; i++) randomTree.insert(order[i], order[i]);
    for (int i = 299; i > 0; i--) {
        int j = std::rand() % (i + 1);
        int temp = order[i]; order[i] = order[j]; order[j] = temp;
    }
    bool randomDeleteOk = true;
    for (int i = 0; i < 300; i++) if (!randomTree.remove(order[i])) randomDeleteOk = false;
    check(randomDeleteOk && randomTree.size() == 0, "B-tree randomized insertion and deletion");

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
