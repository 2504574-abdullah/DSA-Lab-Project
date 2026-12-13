#include "FileManager.h"
#include <fstream>
#include <cstdlib>

static bool splitThree(const std::string& line, std::string& a, std::string& b, std::string& c) {
    int p1 = (int)line.find('|');
    if (p1 < 0) return false;
    int p2 = (int)line.find('|', p1 + 1);
    if (p2 < 0) return false;
    a = line.substr(0, p1);
    b = line.substr(p1 + 1, p2 - p1 - 1);
    c = line.substr(p2 + 1);
    return true;
}

static bool parsePositiveInt(const std::string& text, int& value) {
    if (text.empty()) return false;
    long long number = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        number = number * 10 + text[i] - '0';
        if (number > 1000000) return false;
    }
    value = (int)number;
    return true;
}

std::string FileManager::tablePath(const std::string& name) const {
    return dataDirectory + "/" + name + ".tbl";
}

bool FileManager::fileExists(const std::string& path) const {
    std::ifstream input(path.c_str());
    return input.good();
}

bool FileManager::deleteTableFile(const std::string& name) const {
    if (name.empty()) return false;
    for (int i = 0; i < (int)name.length(); i++) {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_')) return false;
    }
    std::string path = tablePath(name);
    if (!fileExists(path)) return true;
#ifdef _WIN32
    std::string command = "del /q \"" + path + "\" >nul 2>nul";
#else
    std::string command = "rm -f \"" + path + "\"";
#endif
    return std::system(command.c_str()) == 0;
}

bool FileManager::saveTable(const Table* table) const {
    if (!table) return false;
    std::ofstream output(tablePath(table->getName()).c_str());
    if (!output) return false;
    output << "MINIDB1\n";
    output << "TABLE|" << table->getName() << "|" << table->getColumnCount() << "\n";
    for (int i = 0; i < table->getColumnCount(); i++) {
        const Column* column = table->getColumn(i);
        output << "COLUMN|" << column->getName() << "|"
               << (column->getType() == INTEGER ? "INTEGER" : "TEXT") << "|"
               << (column->isPrimaryKey() ? 1 : 0) << "\n";
    }
    for (int i = 0; i < table->getRowCount(); i++) {
        const Record* record = table->getRow(i);
        if (record) output << "ROW|" << record->toLine() << "\n";
    }
    return output.good();
}

Table* FileManager::loadTable(const std::string& name) const {
    std::ifstream input(tablePath(name).c_str());
    if (!input) return nullptr;
    std::string line;
    if (!std::getline(input, line) || line != "MINIDB1") return nullptr;
    if (!std::getline(input, line)) return nullptr;

    std::string tag, storedName, countText;
    if (!splitThree(line, tag, storedName, countText) || tag != "TABLE" || storedName != name)
        return nullptr;
    int columnCount = 0;
    if (!parsePositiveInt(countText, columnCount) || columnCount < 1 || columnCount > 100)
        return nullptr;

    Column* columns = new Column[columnCount];
    for (int i = 0; i < columnCount; i++) {
        if (!std::getline(input, line)) { delete[] columns; return nullptr; }
        std::string first, second, third;
        if (!splitThree(line, first, second, third) || first != "COLUMN") {
            delete[] columns; return nullptr;
        }
        int p = (int)third.find('|');
        if (p < 0) { delete[] columns; return nullptr; }
        std::string typeText = third.substr(0, p);
        std::string keyText = third.substr(p + 1);
        if (typeText != "INTEGER" && typeText != "TEXT") { delete[] columns; return nullptr; }
        if (keyText != "0" && keyText != "1") { delete[] columns; return nullptr; }
        columns[i] = Column(second, typeText == "INTEGER" ? INTEGER : TEXT, keyText == "1");
    }

    Table* table = new Table(name, columns, columnCount);
    delete[] columns;
    while (std::getline(input, line)) {
        if (line.length() < 4 || line.substr(0, 4) != "ROW|") { delete table; return nullptr; }
        Record* record = new Record();
        record->fromLine(line.substr(4));
        if (!table->insertRecord(record)) {
            delete record;
            delete table;
            return nullptr;
        }
    }
    return table;
}

bool FileManager::saveCatalog(const std::string* names, int count) const {
    std::ofstream output((dataDirectory + "/catalog.txt").c_str());
    if (!output) return false;
    output << count << "\n";
    for (int i = 0; i < count; i++) output << names[i] << "\n";
    return output.good();
}

bool FileManager::loadCatalog(std::string*& names, int& count) const {
    names = nullptr;
    count = 0;
    std::ifstream input((dataDirectory + "/catalog.txt").c_str());
    if (!input) return true;
    std::string line;
    if (!std::getline(input, line) || !parsePositiveInt(line, count)) return false;
    if (count < 0 || count > 1000) return false;
    names = count ? new std::string[count] : nullptr;
    for (int i = 0; i < count; i++) {
        if (!std::getline(input, names[i]) || names[i].empty()) {
            delete[] names; names = nullptr; count = 0; return false;
        }
    }
    return true;
}
