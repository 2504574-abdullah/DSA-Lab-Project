
#ifndef QUERYPARSER_H
#define QUERYPARSER_H

#include <string>
#include "Query.h"
#include "Table.h"

class QueryParser {
public:
    Query* parse(const std::string& queryText, Table& table);
};

#endif