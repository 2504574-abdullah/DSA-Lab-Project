#ifndef TABLE_H
#define TABLE_H

#include <string>
#include "Column.h"
#include "Record.h"
#include "BTree.h"
#include "HashTable.h"
#include "DoublyLinkedList.h"

class Table {
private:
    std::string name;
    Column* columns;
    int columnCount;
    Record** rows;
    int rowCount;
    int rowCapacity;
    int primaryKeyIndex;

    BTree<int, Record*> primaryKeyTree;
    HashTable<std::string, DoublyLinkedList<Record*>*> textIndex;
    BTree<int, DoublyLinkedList<Record*>*>** rangeIndexes;
    DoublyLinkedList<std::string> changeLog;

    void growRows();
    bool validateRecord(const Record* record) const;
    bool validateValue(int column, const std::string& value) const;
    int parseInteger(const std::string& value, bool& valid) const;
    std::string makeTextIndexKey(int column, const std::string& value) const;
    void addRecordToIndexes(Record* record);
    void removeRecordFromIndexes(Record* record);
    void addToTextIndex(int column, const std::string& value, Record* record);
    void removeFromTextIndex(int column, const std::string& value, Record* record);
    void addToRangeIndex(int column, int value, Record* record);
    void removeFromRangeIndex(int column, int value, Record* record);
    bool isInList(DoublyLinkedList<Record*>* list, Record* record) const;

public:
    Table(const std::string& tableName, const Column* columnDefinitions, int count);
    ~Table();
    Table(const Table&) = delete;
    Table& operator=(const Table&) = delete;

    std::string getName() const { return name; }
    int getColumnCount() const { return columnCount; }
    int getRowCount() const { return rowCount; }
    int getColumnIndex(const std::string& columnName) const;
    const Column* getColumn(int index) const;

    bool insertRecord(Record* record);
    bool updateRecord(int primaryKey, int column, const std::string& value);
    bool deleteRecord(int primaryKey);
    Record* searchByKey(int primaryKey) const;
    DoublyLinkedList<Record*>* searchByText(const std::string& column, const std::string& value) const;
    DoublyLinkedList<Record*>* searchByText(const std::string& value) const;
    int rangeSearch(const std::string& column, int low, int high) const;

    void printAll() const;
    std::string allRowsAsText() const;
    std::string rangeSearchAsText(const std::string& column, int low, int high) const;
    const Record* getRow(int index) const;
};

#endif
