
#ifndef UPDATEQUERY_H
#define UPDATEQUERY_H

#include <string>
#include "Query.h"

class UpdateQuery : public Query {
private:
    int primaryKey;
    int columnIndex;
    std::string newValue;

public:
    UpdateQuery(int key, int column, const std::string& value);

    std::string execute(Table& table) override;
};

#endif
