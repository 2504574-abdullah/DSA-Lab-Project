
#include "DeleteQuery.h"

DeleteQuery::DeleteQuery(int key) {
    primaryKey = key;
}

std::string DeleteQuery::execute(Table& table) {
    if (table.deleteRecord(primaryKey)) {
        return "Record deleted successfully.";
    }

    return "Record deletion failed. Record not found.";
}
