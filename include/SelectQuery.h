
#ifndef SELECTQUERY_H
#define SELECTQUERY_H

#include "Query.h"
#include "Condition.h"

class SelectQuery : public Query {
private:
    Condition condition;
    bool hasCondition;

public:
    SelectQuery();

    SelectQuery(const Condition& cond);

    std::string execute(Table& table) override;
};

#endif
