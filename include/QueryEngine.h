

#ifndef QUERYENGINE_H
#define QUERYENGINE_H

#include <string>
#include "QueryParser.h"
#include "LRUCache.h"
#include "Queue.h"
#include "Table.h"

class QueryEngine {
private:
    QueryParser parser;
    LRUCache cache;

    Queue<std::string> pendingQueries;
    Queue<std::string> queryHistory;

    Table* activeTable;

    int cacheHits;
    int cacheMisses;

public:
    QueryEngine(int cacheCapacity = 5);

    void setActiveTable(Table* table);

    void submit(const std::string& queryText);

    void runNext();

    std::string executeQuery(const std::string& queryText, Table& table);

    void printHistory();

    void clearHistory();

    void printCacheStats() const;
};

#endif
