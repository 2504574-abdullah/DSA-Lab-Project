
#include "QueryEngine.h"
#include <iostream>

// Constructor
QueryEngine::QueryEngine(int cacheCapacity)
    : cache(cacheCapacity),
      activeTable(nullptr),
      cacheHits(0),
      cacheMisses(0) {
}

// Set the currently selected table.
void QueryEngine::setActiveTable(Table* table) {
    activeTable = table;
    cache.clear();
}

// Add a query to the pending queue and history.
void QueryEngine::submit(const std::string& queryText) {
    if (queryText.empty()) {
        return;
    }

    pendingQueries.enqueue(queryText);
    queryHistory.enqueue(queryText);
}

// Execute the next pending query.
void QueryEngine::runNext() {
    if (pendingQueries.isEmpty()) {
        std::cout << "No pending queries.\n";
        return;
    }

    if (activeTable == nullptr) {
        std::cout << "No active table selected.\n";
        pendingQueries.dequeue();
        return;
    }

    std::string queryText = pendingQueries.dequeue();

    std::string result = executeQuery(queryText, *activeTable);

    std::cout << result << "\n";
}

// Execute a query using the parser and cache.
std::string QueryEngine::executeQuery(
    const std::string& queryText,
    Table& table
) {
    std::string upperQuery = queryText;

    // Convert command to uppercase for checking its type.
    for (int i = 0; i < (int)upperQuery.length(); i++) {
        if (upperQuery[i] >= 'a' && upperQuery[i] <= 'z') {
            upperQuery[i] = upperQuery[i] - 32;
        }
    }

    // Check whether this is a SELECT query.
    bool isSelect =
        upperQuery == "SELECT" ||
        upperQuery.substr(0, 7) == "SELECT ";

    // Include table name in the cache key.
    std::string cacheKey = table.getName() + "|" + queryText;

    // Check cache for SELECT queries.
    if (isSelect) {
        std::string cachedResult;

        if (cache.get(cacheKey, cachedResult)) {
            cacheHits++;
            return cachedResult;
        }

        cacheMisses++;
    }

    // Parse the query.
    Query* query = parser.parse(queryText, table);

    if (query == nullptr) {
        if (!isSelect) {
            cache.clear();
        }

        return "Invalid or unsupported SQL query.";
    }

    // Execute the query.
    std::string result = query->execute(table);

    // Release the Query object.
    delete query;

    // Only SELECT results are cached.
    if (isSelect) {
        cache.put(cacheKey, result);
    } else {
        // Clear old SELECT results after a modification.
        cache.clear();
    }

    return result;
}

// Display previously submitted queries.
void QueryEngine::printHistory() {
    if (queryHistory.isEmpty()) {
        std::cout << "No query history available.\n";
        return;
    }

    int total = queryHistory.size();

    std::cout << "\nQuery History:\n";

    for (int i = 0; i < total; i++) {
        std::string query = queryHistory.dequeue();

        std::cout << i + 1 << ". " << query << "\n";

        // Put the query back into the queue.
        queryHistory.enqueue(query);
    }
}

// Clear query history.
void QueryEngine::clearHistory() {
    queryHistory.clear();
}

// Display cache statistics.
void QueryEngine::printCacheStats() const {
    std::cout << "\nLRU Cache Statistics:\n";
    std::cout << "Cache entries: " << cache.size() << "\n";
    std::cout << "Cache hits: " << cacheHits << "\n";
    std::cout << "Cache misses: " << cacheMisses << "\n";
}
