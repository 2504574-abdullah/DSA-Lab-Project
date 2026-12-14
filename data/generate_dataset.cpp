#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ofstream catalog("data/catalog.txt");
    std::ofstream table("data/students.tbl");
    if (!catalog || !table) {
        std::cout << "Could not open data files. Run this program from the project root and create the data folder first.\n";
        return 1;
    }

    catalog << "1\nstudents\n";
    table << "MINIDB1\n";
    table << "TABLE|students|3\n";
    table << "COLUMN|id|INTEGER|1\n";
    table << "COLUMN|name|TEXT|0\n";
    table << "COLUMN|age|INTEGER|0\n";

    for (int i = 1; i <= 1000; i++) {
        table << "ROW|" << i << "|Student_" << i << "|" << (18 + (i % 50)) << "\n";
    }

    if (!catalog.good() || !table.good()) {
        std::cout << "Dataset could not be written completely.\n";
        return 1;
    }
    std::cout << "Generated 1,000 student records in data/students.tbl\n";
    return 0;
}
