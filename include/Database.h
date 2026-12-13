#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include "FileManager.h"
#include "QueryEngine.h"

class Database {
private:
    Table** tables;
    int tableCount;
    int tableCapacity;
    FileManager fileManager;
    QueryEngine queryEngine;
    Table* activeTable;

    void growTables();
    bool validTableName(const std::string& name) const;
    std::string readLine(const std::string& prompt) const;
    int readInteger(const std::string& prompt, int minimum, int maximum) const;
    void createTableMenu();
    void selectTableMenu();
    void executeQueryMenu();
    void generateDatasetMenu();
public:
    Database();
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool createTable(const std::string& name, const Column* columns, int count);
    bool dropTable(const std::string& name);
    Table* getTable(const std::string& name) const;
    void loadAll();
    bool saveAll() const;
    void runMenu();
};

#endif
