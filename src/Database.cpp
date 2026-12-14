#include "Database.h"
#include <iostream>

Database::Database()
    : tables(new Table*[5]), tableCount(0), tableCapacity(5),
      fileManager("data"), queryEngine(5), activeTable(nullptr) {
    for (int i = 0; i < tableCapacity; i++) tables[i] = nullptr;
}

Database::~Database() {
    saveAll();
    for (int i = 0; i < tableCount; i++) delete tables[i];
    delete[] tables;
}

void Database::growTables() {
    int newCapacity = tableCapacity * 2;
    Table** replacement = new Table*[newCapacity];
    for (int i = 0; i < newCapacity; i++) replacement[i] = nullptr;
    for (int i = 0; i < tableCount; i++) replacement[i] = tables[i];
    delete[] tables;
    tables = replacement;
    tableCapacity = newCapacity;
}

bool Database::validTableName(const std::string& name) const {
    if (name.empty() || name.length() > 40) return false;
    for (int i = 0; i < (int)name.length(); i++) {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_')) return false;
    }
    return true;
}

std::string Database::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int Database::readInteger(const std::string& prompt, int minimum, int maximum) const {
    while (true) {
        std::string text = readLine(prompt);
        if (!text.empty()) {
            int i = 0;
            bool negative = false;
            if (text[0] == '-') { negative = true; i = 1; }
            long long value = 0;
            bool valid = i < (int)text.length();
            for (; i < (int)text.length(); i++) {
                if (text[i] < '0' || text[i] > '9') { valid = false; break; }
                value = value * 10 + text[i] - '0';
                if (value > 2147483647LL) { valid = false; break; }
            }
            if (valid) {
                if (negative) value = -value;
                if (value >= minimum && value <= maximum) return (int)value;
            }
        }
        std::cout << "Invalid input. Enter a number from " << minimum << " to " << maximum << ".\n";
    }
}

bool Database::createTable(const std::string& name, const Column* columns, int count) {
    if (!validTableName(name) || !columns || count < 1 || count > 20 || getTable(name)) return false;
    int primaryCount = 0;
    for (int i = 0; i < count; i++) {
        if (columns[i].getName().empty()) return false;
        for (int k = 0; k < (int)columns[i].getName().length(); k++) {
            char ch = columns[i].getName()[k];
            bool validChar = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                             (ch >= '0' && ch <= '9') || ch == '_';
            if (!validChar || (k == 0 && ch >= '0' && ch <= '9')) return false;
        }
        for (int j = 0; j < i; j++) if (columns[i].getName() == columns[j].getName()) return false;
        if (columns[i].isPrimaryKey()) {
            primaryCount++;
            if (columns[i].getType() != INTEGER) return false;
        }
    }
    if (primaryCount != 1) return false;
    if (tableCount == tableCapacity) growTables();
    Table* table = new Table(name, columns, count);
    tables[tableCount++] = table;
    activeTable = table;
    queryEngine.setActiveTable(activeTable);
    saveAll();
    return true;
}

bool Database::dropTable(const std::string& name) {
    for (int i = 0; i < tableCount; i++) {
        if (tables[i]->getName() == name) {
            if (activeTable == tables[i]) {
                activeTable = nullptr;
                queryEngine.setActiveTable(nullptr);
            }
            delete tables[i];
            fileManager.deleteTableFile(name);
            for (int j = i + 1; j < tableCount; j++) tables[j - 1] = tables[j];
            tables[--tableCount] = nullptr;
            saveAll();
            return true;
        }
    }
    return false;
}

Table* Database::getTable(const std::string& name) const {
    for (int i = 0; i < tableCount; i++) if (tables[i]->getName() == name) return tables[i];
    return nullptr;
}

void Database::loadAll() {
    std::string* names = nullptr;
    int count = 0;
    if (!fileManager.loadCatalog(names, count)) {
        std::cout << "Warning: catalog file could not be read. Starting with an empty database.\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        Table* table = fileManager.loadTable(names[i]);
        if (table) {
            if (tableCount == tableCapacity) growTables();
            tables[tableCount++] = table;
        } else std::cout << "Warning: table '" << names[i] << "' could not be loaded.\n";
    }
    delete[] names;
    if (tableCount > 0) {
        activeTable = tables[0];
        queryEngine.setActiveTable(activeTable);
    }
}

bool Database::saveAll() const {
    bool success = true;
    std::string* names = tableCount ? new std::string[tableCount] : nullptr;
    for (int i = 0; i < tableCount; i++) {
        names[i] = tables[i]->getName();
        if (!fileManager.saveTable(tables[i])) success = false;
    }
    if (!fileManager.saveCatalog(names, tableCount)) success = false;
    delete[] names;
    return success;
}

void Database::createTableMenu() {
    std::string name = readLine("Table name (letters, numbers, underscore): ");
    int count = readInteger("Number of columns (1-20): ", 1, 20);
    Column* columns = new Column[count];
    int primaryCount = 0;
    for (int i = 0; i < count; i++) {
        std::string columnName = readLine("Column " + std::to_string(i + 1) + " name: ");
        int type = readInteger("Type (1 = INTEGER, 2 = TEXT): ", 1, 2);
        int primary = readInteger("Primary key? (1 = yes, 0 = no): ", 0, 1);
        columns[i] = Column(columnName, type == 1 ? INTEGER : TEXT, primary == 1);
        if (primary == 1) primaryCount++;
    }
    if (primaryCount != 1) std::cout << "A table must have exactly one INTEGER primary key.\n";
    else if (createTable(name, columns, count)) std::cout << "Table created and selected: " << name << "\n";
    else std::cout << "Could not create table. Check name, duplicate columns or primary key.\n";
    delete[] columns;
}

void Database::selectTableMenu() {
    if (tableCount == 0) { std::cout << "No tables exist. Create a table first.\n"; return; }
    std::cout << "Available tables:\n";
    for (int i = 0; i < tableCount; i++)
        std::cout << i + 1 << ". " << tables[i]->getName() << " (" << tables[i]->getRowCount() << " rows)\n";
    int choice = readInteger("Select table number: ", 1, tableCount);
    activeTable = tables[choice - 1];
    queryEngine.setActiveTable(activeTable);
    std::cout << "Active table: " << activeTable->getName() << "\n";
}

void Database::executeQueryMenu() {
    if (!activeTable) { std::cout << "Select or create a table first.\n"; return; }
    std::cout << "Active table: " << activeTable->getName() << "\n";
    std::string query = readLine("SQL> ");
    queryEngine.submit(query);
    queryEngine.runNext();
    saveAll();
}

void Database::generateDatasetMenu() {
    if (!activeTable) {
        Column defaults[3] = { Column("id", INTEGER, true), Column("name", TEXT), Column("age", INTEGER) };
        if (!createTable("students", defaults, 3)) { std::cout << "Could not create default students table.\n"; return; }
    }
    int primary = -1;
    for (int c = 0; c < activeTable->getColumnCount(); c++)
        if (activeTable->getColumn(c)->isPrimaryKey()) primary = c;
    if (primary < 0 || activeTable->getColumn(primary)->getType() != INTEGER) {
        std::cout << "Dataset generation requires an INTEGER primary key.\n"; return;
    }
    int inserted = 0;
    int start = 100000;
    for (int i = 0; i < 1000; i++) {
        Record* record = new Record(activeTable->getColumnCount());
        for (int c = 0; c < activeTable->getColumnCount(); c++) {
            if (c == primary) record->setField(c, std::to_string(start + i));
            else if (activeTable->getColumn(c)->getType() == INTEGER)
                record->setField(c, std::to_string(18 + (i % 50)));
            else record->setField(c, "Generated_" + std::to_string(i + 1));
        }
        if (activeTable->insertRecord(record)) inserted++;
        else delete record;
    }
    std::cout << inserted << " generated record(s) inserted into " << activeTable->getName() << ".\n";
    saveAll();
}

void Database::runMenu() {
    bool running = true;
    while (running) {
        std::cout << "\n========== MINI DATABASE ENGINE =========="
                  << "\n1. Create table"
                  << "\n2. List / select table"
                  << "\n3. Execute SQL query"
                  << "\n4. Display active table"
                  << "\n5. Generate 1,000 test records"
                  << "\n6. Save all tables"
                  << "\n7. Show LRU cache statistics"
                  << "\n8. Drop table"
                  << "\n0. Exit"
                  << "\n===========================================\n";
        int choice = readInteger("Choose option: ", 0, 8);
        if (choice == 1) createTableMenu();
        else if (choice == 2) selectTableMenu();
        else if (choice == 3) executeQueryMenu();
        else if (choice == 4) {
            if (activeTable) activeTable->printAll();
            else std::cout << "No active table.\n";
        }
        else if (choice == 5) generateDatasetMenu();
        else if (choice == 6) std::cout << (saveAll() ? "All tables saved.\n" : "Save failed. Ensure the data folder exists.\n");
        else if (choice == 7) queryEngine.printCacheStats();
        else if (choice == 8) {
            std::string name = readLine("Table name to drop: ");
            std::cout << (dropTable(name) ? "Table dropped.\n" : "Table not found.\n");
        }
        else running = false;
    }
    saveAll();
}
