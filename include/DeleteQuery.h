
#ifndef DELETEQUERY_H
#define DELETEQUERY_H

#include "Query.h"

class DeleteQuery : public Query {
private:
    int primaryKey;

public:
    DeleteQuery(int key);

    std::string execute(Table& table) override;
};

#endif
