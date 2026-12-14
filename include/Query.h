
#ifndef QUERY_H
#define QUERY_H

#include <string>
#include "Table.h"

class Query {
public:
    virtual std::string execute(Table& table) = 0;

    virtual ~Query() {
    }
};

#endif
