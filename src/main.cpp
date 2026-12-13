#include <iostream>
#include "Database.h"

int main() {
    std::cout << "CS 216L - Group 13 - P11 Mini Database Engine\n";
    std::cout << "Group Leader: Abdullah Jadoon (2504574)\n";
    Database database;
    database.loadAll();
    database.runMenu();
    return 0;
}
