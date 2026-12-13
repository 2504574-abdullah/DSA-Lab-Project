#include "Table.h"
#include <iostream>

Table::Table(const std::string& tableName, const Column* definitions, int count)
    : name(tableName), columns(nullptr), columnCount(count), rows(nullptr), rowCount(0),
      rowCapacity(10), primaryKeyIndex(-1), primaryKeyTree(3), textIndex(31), rangeIndexes(nullptr) {
    if (columnCount < 0) columnCount = 0;
    columns = columnCount ? new Column[columnCount] : nullptr;
    rangeIndexes = columnCount ? new BTree<int, DoublyLinkedList<Record*>*>*[columnCount] : nullptr;
    for (int i = 0; i < columnCount; i++) {
        columns[i] = definitions[i];
        rangeIndexes[i] = nullptr;
        if (columns[i].isPrimaryKey()) primaryKeyIndex = i;
        if (columns[i].getType() == INTEGER)
            rangeIndexes[i] = new BTree<int, DoublyLinkedList<Record*>*>(3);
    }
    rows = new Record*[rowCapacity];
    for (int i = 0; i < rowCapacity; i++) rows[i] = nullptr;
}

Table::~Table() {
    for (int i = 0; i < textIndex.bucketCount(); i++) {
        HashNode<std::string, DoublyLinkedList<Record*>*>* node = textIndex.getBucketHead(i);
        while (node) {
            delete node->value;
            node = node->next;
        }
    }
    for (int c = 0; c < columnCount; c++) {
        if (rangeIndexes && rangeIndexes[c]) {
            int total = rangeIndexes[c]->size();
            if (total > 0) {
                DoublyLinkedList<Record*>*** lists = new DoublyLinkedList<Record*>**[total];
                int used = rangeIndexes[c]->rangeSearch(-2147483647 - 1, 2147483647, lists, total);
                for (int j = 0; j < used && j < total; j++) delete *lists[j];
                delete[] lists;
            }
            delete rangeIndexes[c];
        }
    }
    for (int i = 0; i < rowCount; i++) delete rows[i];
    delete[] rows;
    delete[] rangeIndexes;
    delete[] columns;
}

void Table::growRows() {
    int newCapacity = rowCapacity * 2;
    Record** replacement = new Record*[newCapacity];
    for (int i = 0; i < newCapacity; i++) replacement[i] = nullptr;
    for (int i = 0; i < rowCount; i++) replacement[i] = rows[i];
    delete[] rows;
    rows = replacement;
    rowCapacity = newCapacity;
}

int Table::parseInteger(const std::string& value, bool& valid) const {
    valid = false;
    if (value.empty()) return 0;
    int i = 0;
    bool negative = false;
    if (value[0] == '-') { negative = true; i = 1; }
    if (i == (int)value.length()) return 0;
    long long number = 0;
    for (; i < (int)value.length(); i++) {
        if (value[i] < '0' || value[i] > '9') return 0;
        number = number * 10 + (value[i] - '0');
        if (number > 2147483647LL + (negative ? 1LL : 0LL)) return 0;
    }
    valid = true;
    return negative ? (int)(-number) : (int)number;
}

bool Table::validateValue(int column, const std::string& value) const {
    if (column < 0 || column >= columnCount || value.empty()) return false;
    for (int i = 0; i < (int)value.length(); i++)
        if (value[i] == '|' || value[i] == '\n' || value[i] == '\r') return false;
    if (columns[column].getType() == INTEGER) {
        bool valid = false;
        parseInteger(value, valid);
        return valid;
    }
    return true;
}

bool Table::validateRecord(const Record* record) const {
    if (!record || record->getFieldCount() != columnCount || primaryKeyIndex < 0) return false;
    for (int i = 0; i < columnCount; i++)
        if (!validateValue(i, record->getField(i))) return false;
    return true;
}

std::string Table::makeTextIndexKey(int column, const std::string& value) const {
    return std::to_string(column) + "|" + value;
}

void Table::addToTextIndex(int column, const std::string& value, Record* record) {
    std::string key = makeTextIndexKey(column, value);
    DoublyLinkedList<Record*>** found = textIndex.get(key);
    if (!found) {
        DoublyLinkedList<Record*>* list = new DoublyLinkedList<Record*>();
        list->pushBack(record);
        textIndex.put(key, list);
    } else (*found)->pushBack(record);
}

void Table::removeFromTextIndex(int column, const std::string& value, Record* record) {
    std::string key = makeTextIndexKey(column, value);
    DoublyLinkedList<Record*>** found = textIndex.get(key);
    if (!found || !*found) return;
    DNode<Record*>* node = (*found)->getHead();
    while (node) {
        if (node->data == record) { (*found)->remove(node); break; }
        node = node->next;
    }
    if ((*found)->isEmpty()) { delete *found; textIndex.remove(key); }
}

void Table::addToRangeIndex(int column, int value, Record* record) {
    if (!rangeIndexes[column]) return;
    DoublyLinkedList<Record*>** found = rangeIndexes[column]->search(value);
    if (!found) {
        DoublyLinkedList<Record*>* list = new DoublyLinkedList<Record*>();
        list->pushBack(record);
        rangeIndexes[column]->insert(value, list);
    } else (*found)->pushBack(record);
}

void Table::removeFromRangeIndex(int column, int value, Record* record) {
    if (!rangeIndexes[column]) return;
    DoublyLinkedList<Record*>** found = rangeIndexes[column]->search(value);
    if (!found || !*found) return;
    DNode<Record*>* node = (*found)->getHead();
    while (node) {
        if (node->data == record) { (*found)->remove(node); break; }
        node = node->next;
    }
    if ((*found)->isEmpty()) { delete *found; rangeIndexes[column]->remove(value); }
}

void Table::addRecordToIndexes(Record* record) {
    bool valid = false;
    int primary = parseInteger(record->getField(primaryKeyIndex), valid);
    if (valid) primaryKeyTree.insert(primary, record);
    for (int c = 0; c < columnCount; c++) {
        if (columns[c].getType() == TEXT)
            addToTextIndex(c, record->getField(c), record);
        else {
            int value = parseInteger(record->getField(c), valid);
            if (valid) addToRangeIndex(c, value, record);
        }
    }
}

void Table::removeRecordFromIndexes(Record* record) {
    bool valid = false;
    int primary = parseInteger(record->getField(primaryKeyIndex), valid);
    if (valid) primaryKeyTree.remove(primary);
    for (int c = 0; c < columnCount; c++) {
        if (columns[c].getType() == TEXT)
            removeFromTextIndex(c, record->getField(c), record);
        else {
            int value = parseInteger(record->getField(c), valid);
            if (valid) removeFromRangeIndex(c, value, record);
        }
    }
}

bool Table::isInList(DoublyLinkedList<Record*>* list, Record* record) const {
    if (!list) return false;
    for (DNode<Record*>* node = list->getHead(); node; node = node->next)
        if (node->data == record) return true;
    return false;
}

int Table::getColumnIndex(const std::string& columnName) const {
    for (int i = 0; i < columnCount; i++) if (columns[i].getName() == columnName) return i;
    return -1;
}

const Column* Table::getColumn(int index) const {
    return (index < 0 || index >= columnCount) ? nullptr : &columns[index];
}

bool Table::insertRecord(Record* record) {
    if (!validateRecord(record)) return false;
    bool valid = false;
    int key = parseInteger(record->getField(primaryKeyIndex), valid);
    if (!valid || primaryKeyTree.contains(key)) return false;
    if (rowCount == rowCapacity) growRows();
    rows[rowCount++] = record;
    addRecordToIndexes(record);
    changeLog.pushBack("INSERT primary key " + record->getField(primaryKeyIndex));
    return true;
}

bool Table::updateRecord(int primaryKey, int column, const std::string& value) {
    if (column < 0 || column >= columnCount || !validateValue(column, value)) return false;
    Record** found = primaryKeyTree.search(primaryKey);
    if (!found || !*found) return false;
    Record* record = *found;
    if (record->getField(column) == value) return true;
    if (columns[column].isPrimaryKey()) {
        bool valid = false;
        int newKey = parseInteger(value, valid);
        if (!valid || primaryKeyTree.contains(newKey)) return false;
    }
    removeRecordFromIndexes(record);
    record->setField(column, value);
    addRecordToIndexes(record);
    changeLog.pushBack("UPDATE primary key " + value);
    return true;
}

bool Table::deleteRecord(int primaryKey) {
    Record** found = primaryKeyTree.search(primaryKey);
    if (!found || !*found) return false;
    Record* record = *found;
    removeRecordFromIndexes(record);
    for (int i = 0; i < rowCount; i++) {
        if (rows[i] == record) {
            for (int j = i + 1; j < rowCount; j++) rows[j - 1] = rows[j];
            rows[--rowCount] = nullptr;
            break;
        }
    }
    changeLog.pushBack("DELETE primary key " + std::to_string(primaryKey));
    delete record;
    return true;
}

Record* Table::searchByKey(int primaryKey) const {
    Record** found = primaryKeyTree.search(primaryKey);
    return found ? *found : nullptr;
}

DoublyLinkedList<Record*>* Table::searchByText(const std::string& column, const std::string& value) const {
    int index = getColumnIndex(column);
    if (index < 0 || columns[index].getType() != TEXT) return nullptr;
    DoublyLinkedList<Record*>** found = textIndex.get(makeTextIndexKey(index, value));
    return found ? *found : nullptr;
}

DoublyLinkedList<Record*>* Table::searchByText(const std::string& value) const {
    for (int i = 0; i < columnCount; i++) {
        if (columns[i].getType() == TEXT) {
            DoublyLinkedList<Record*>* found = searchByText(columns[i].getName(), value);
            if (found) return found;
        }
    }
    return nullptr;
}

int Table::rangeSearch(const std::string& column, int low, int high) const {
    int index = getColumnIndex(column);
    if (index < 0 || !rangeIndexes[index] || low > high) return 0;
    int totalKeys = rangeIndexes[index]->size();
    if (totalKeys == 0) return 0;
    DoublyLinkedList<Record*>*** lists = new DoublyLinkedList<Record*>**[totalKeys];
    int listCount = rangeIndexes[index]->rangeSearch(low, high, lists, totalKeys);
    int totalRecords = 0;
    for (int i = 0; i < listCount && i < totalKeys; i++)
        if (lists[i] && *lists[i]) totalRecords += (*lists[i])->size();
    delete[] lists;
    return totalRecords;
}

std::string Table::allRowsAsText() const {
    std::string output;
    for (int i = 0; i < columnCount; i++) {
        if (i) output += " | ";
        output += columns[i].getName();
    }
    output += "\n";
    for (int i = 0; i < rowCount; i++) {
        for (int c = 0; c < columnCount; c++) {
            if (c) output += " | ";
            output += rows[i]->getField(c);
        }
        output += "\n";
    }
    output += std::to_string(rowCount) + " record(s).\n";
    return output;
}

std::string Table::rangeSearchAsText(const std::string& column, int low, int high) const {
    std::string output;
    int index = getColumnIndex(column);
    if (index < 0 || !rangeIndexes[index] || low > high) return "Invalid numeric range column.\n";
    for (int c = 0; c < columnCount; c++) {
        if (c) output += " | ";
        output += columns[c].getName();
    }
    output += "\n";
    int totalKeys = rangeIndexes[index]->size();
    int found = 0;
    if (totalKeys > 0) {
        DoublyLinkedList<Record*>*** lists = new DoublyLinkedList<Record*>**[totalKeys];
        int listCount = rangeIndexes[index]->rangeSearch(low, high, lists, totalKeys);
        for (int i = 0; i < listCount && i < totalKeys; i++) {
            if (!lists[i] || !*lists[i]) continue;
            for (DNode<Record*>* node = (*lists[i])->getHead(); node; node = node->next) {
                Record* record = node->data;
                for (int c = 0; c < columnCount; c++) {
                    if (c) output += " | ";
                    output += record->getField(c);
                }
                output += "\n";
                found++;
            }
        }
        delete[] lists;
    }
    output += std::to_string(found) + " record(s) found.\n";
    return output;
}

void Table::printAll() const { std::cout << allRowsAsText(); }
const Record* Table::getRow(int index) const { return (index < 0 || index >= rowCount) ? nullptr : rows[index]; }
