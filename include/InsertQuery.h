
#ifndef INSERTQUERY_H
#define INSERTQUERY_H

#include "Query.h"
#include "Record.h"

class InsertQuery : public Query {
private:
    Record* record;

public:
    InsertQuery(Record* newRecord);

    std::string execute(Table& table) override;
};

#endif
