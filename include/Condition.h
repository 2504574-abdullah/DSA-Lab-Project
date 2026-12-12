
#ifndef CONDITION_H
#define CONDITION_H

#include <string>
using namespace std;

class Condition {
private:
    string columnName;
    string operation;
    string value;

public:
    Condition() {
        columnName = "";
        operation = "";
        value = "";
    }

    Condition(const string& column, const string& op, const string& val) {
        columnName = column;
        operation = op;
        value = val;
    }

    string getColumnName() const {
        return columnName;
    }

    string getOperation() const {
        return operation;
    }

    string getValue() const {
        return value;
    }

    bool isValid() const {
        return columnName != "" &&
               operation != "" &&
               value != "";
    }
};

#endif
