
#include "SelectQuery.h"
#include "Column.h"

SelectQuery::SelectQuery() {
    hasCondition = false;
}

SelectQuery::SelectQuery(const Condition& cond) {
    condition = cond;
    hasCondition = true;
}

std::string SelectQuery::execute(Table& table) {

    // If there is no WHERE condition, display all records.
    if (!hasCondition) {
        return table.allRowsAsText();
    }

    // Check whether the condition is valid.
    if (!condition.isValid()) {
        return "Invalid WHERE condition.";
    }

    // Find the column index using its name.
    int columnIndex = table.getColumnIndex(condition.getColumnName());

    if (columnIndex == -1) {
        return "Column not found.";
    }

    const Column* column = table.getColumn(columnIndex);

    if (column == nullptr) {
        return "Invalid column.";
    }

    std::string operation = condition.getOperation();
    std::string searchValue = condition.getValue();

    // Range comparisons are supported only for INTEGER columns.
    if (column->getType() == TEXT &&
        operation != "=" && operation != "!=") {
        return "Range comparisons are only supported for INTEGER columns.";
    }

    std::string result = "";
    int matchedCount = 0;

    // Check every record in the table.
    for (int i = 0; i < table.getRowCount(); i++) {

        const Record* record = table.getRow(i);

        if (record == nullptr) {
            continue;
        }

        std::string fieldValue = record->getField(columnIndex);
        bool matches = false;

        if (operation == "=") {
            matches = (fieldValue == searchValue);
        }
        else if (operation == "!=") {
            matches = (fieldValue != searchValue);
        }
        else if (column->getType() == INTEGER) {

            int fieldNumber = 0;
            int searchNumber = 0;

            bool fieldValid = true;
            bool searchValid = true;

            // Convert the record value into an integer.
            if (fieldValue == "") {
                fieldValid = false;
            } else {
                int start = (fieldValue[0] == '-') ? 1 : 0;

                if (start == (int)fieldValue.length()) {
                    fieldValid = false;
                }

                for (int j = start; j < (int)fieldValue.length(); j++) {
                    if (fieldValue[j] < '0' || fieldValue[j] > '9') {
                        fieldValid = false;
                        break;
                    }
                }

                if (fieldValid) {
                    fieldNumber = std::stoi(fieldValue);
                }
            }

            // Convert the condition value into an integer.
            if (searchValue == "") {
                searchValid = false;
            } else {
                int start = (searchValue[0] == '-') ? 1 : 0;

                if (start == (int)searchValue.length()) {
                    searchValid = false;
                }

                for (int j = start; j < (int)searchValue.length(); j++) {
                    if (searchValue[j] < '0' || searchValue[j] > '9') {
                        searchValid = false;
                        break;
                    }
                }

                if (searchValid) {
                    searchNumber = std::stoi(searchValue);
                }
            }

            if (!fieldValid || !searchValid) {
                continue;
            }

            if (operation == ">") {
                matches = fieldNumber > searchNumber;
            }
            else if (operation == "<") {
                matches = fieldNumber < searchNumber;
            }
            else if (operation == ">=") {
                matches = fieldNumber >= searchNumber;
            }
            else if (operation == "<=") {
                matches = fieldNumber <= searchNumber;
            }
            else {
                return "Unsupported comparison operator.";
            }
        }
        else {
            return "Unsupported comparison operator.";
        }

        // Add matching records to the result.
        if (matches) {
            result += record->toLine();
            result += "\n";
            matchedCount++;
        }
    }

    if (matchedCount == 0) {
        return "No matching records found.";
    }

    return result;
}
