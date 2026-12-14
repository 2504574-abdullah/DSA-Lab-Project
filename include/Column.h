#ifndef COLUMN_H
#define COLUMN_H

#include <string>
#include "ColumnType.h"

class Column {
private:
    std::string name;
    ColumnType type;
    bool primaryKey;
public:
    Column() : name(""), type(TEXT), primaryKey(false) {}
    Column(const std::string& columnName, ColumnType columnType, bool isPrimaryKey = false)
        : name(columnName), type(columnType), primaryKey(isPrimaryKey) {}
    std::string getName() const { return name; }
    ColumnType getType() const { return type; }
    bool isPrimaryKey() const { return primaryKey; }
};

#endif
