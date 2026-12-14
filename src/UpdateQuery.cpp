
#include "UpdateQuery.h"

UpdateQuery::UpdateQuery(int key, int column, const std::string& value) {
    primaryKey = key;
    columnIndex = column;
    newValue = value;
}

std::string UpdateQuery::execute(Table& table) {
    if (table.updateRecord(primaryKey, columnIndex, newValue)) {
        return "Record updated successfully.";
    }

    return "Record update failed. Check the primary key and column value.";
}
