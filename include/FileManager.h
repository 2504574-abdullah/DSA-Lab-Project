#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include "Table.h"

class FileManager {
private:
    std::string dataDirectory;
    std::string tablePath(const std::string& name) const;
public:
    explicit FileManager(const std::string& directory = "data") : dataDirectory(directory) {}
    bool saveTable(const Table* table) const;
    Table* loadTable(const std::string& name) const;
    bool fileExists(const std::string& path) const;
    bool deleteTableFile(const std::string& name) const;
    bool saveCatalog(const std::string* names, int count) const;
    bool loadCatalog(std::string*& names, int& count) const;
};

#endif
