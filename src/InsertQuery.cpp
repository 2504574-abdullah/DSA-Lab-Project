
#include "InsertQuery.h"

InsertQuery::InsertQuery(Record* newRecord) {
    record = newRecord;
}

std::string InsertQuery::execute(Table& table) {
    if (record == nullptr) {
        return "Insert failed. Invalid record.";
    }

    if (table.insertRecord(record)) {
        record = nullptr;
        return "Record inserted successfully.";
    }

    delete record;
    record = nullptr;

    return "Insert failed. Invalid or duplicate record.";
}
