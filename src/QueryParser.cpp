
#include "QueryParser.h"
#include "SelectQuery.h"
#include "InsertQuery.h"
#include "UpdateQuery.h"
#include "DeleteQuery.h"
#include "Condition.h"
#include "Record.h"

// Remove spaces from the beginning and end.
static std::string trim(const std::string& text) {
    int start = 0;
    int end = (int)text.length() - 1;

    while (start <= end && text[start] == ' ') {
        start++;
    }

    while (end >= start && text[end] == ' ') {
        end--;
    }

    return text.substr(start, end - start + 1);
}

// Convert command text to uppercase.
static std::string toUpper(const std::string& text) {
    std::string result = text;

    for (int i = 0; i < (int)result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = result[i] - 32;
        }
    }

    return result;
}

// Remove surrounding single or double quotation marks.
static std::string removeQuotes(const std::string& text) {
    std::string value = trim(text);

    if (value.length() >= 2) {
        if ((value[0] == '\'' && value[value.length() - 1] == '\'') ||
            (value[0] == '"' && value[value.length() - 1] == '"')) {
            return value.substr(1, value.length() - 2);
        }
    }

    return value;
}

// Convert a string into an integer safely.
static bool parseInteger(const std::string& text, int& result) {
    std::string value = trim(text);

    if (value.empty()) {
        return false;
    }

    int i = 0;
    bool negative = false;

    if (value[0] == '-') {
        negative = true;
        i++;
    }

    if (i == (int)value.length()) {
        return false;
    }

    long long number = 0;
    long long limit = negative ? 2147483648LL : 2147483647LL;

    for (; i < (int)value.length(); i++) {
        if (value[i] < '0' || value[i] > '9') {
            return false;
        }

        number = number * 10 + (value[i] - '0');

        if (number > limit) {
            return false;
        }
    }

    if (negative) {
        number = -number;
    }

    result = (int)number;
    return true;
}

// Parse the SQL command.
Query* QueryParser::parse(const std::string& queryText, Table& table) {

    std::string query = trim(queryText);
    std::string upperQuery = toUpper(query);

    if (query.empty()) {
        return nullptr;
    }

    // SELECT command
    if (upperQuery == "SELECT") {
        return new SelectQuery();
    }

    if (upperQuery.length() > 7 &&
        upperQuery.substr(0, 7) == "SELECT ") {

        std::string conditionText = trim(query.substr(7));

        if (toUpper(conditionText).substr(0, 6) == "WHERE ") {
            conditionText = trim(conditionText.substr(6));

            std::string operation = "";
            int operatorPosition = -1;

            // Find the comparison operator.
            const std::string operators[] = {
                ">=", "<=", "!=", "=", ">", "<"
            };

            for (int i = 0; i < 6; i++) {
                operatorPosition = (int)conditionText.find(operators[i]);

                if (operatorPosition != -1) {
                    operation = operators[i];
                    break;
                }
            }

            if (operatorPosition == -1) {
                return nullptr;
            }

            std::string columnName =
                trim(conditionText.substr(0, operatorPosition));

            std::string value =
                removeQuotes(conditionText.substr(
                    operatorPosition + operation.length()
                ));

            Condition condition(columnName, operation, value);

            return new SelectQuery(condition);
        }
    }

    // INSERT command
    if (upperQuery.length() > 7 &&
        upperQuery.substr(0, 7) == "INSERT ") {

        std::string values = trim(query.substr(7));

        Record* record = new Record(table.getColumnCount());

        int field = 0;
        int start = 0;

        for (int i = 0; i <= (int)values.length(); i++) {

            if (i == (int)values.length() || values[i] == ',') {

                if (field >= table.getColumnCount()) {
                    delete record;
                    return nullptr;
                }

                std::string value =
                    removeQuotes(values.substr(start, i - start));

                record->setField(field, value);

                field++;
                start = i + 1;
            }
        }

        if (field != table.getColumnCount()) {
            delete record;
            return nullptr;
        }

        return new InsertQuery(record);
    }

    // UPDATE command
    if (upperQuery.length() > 7 &&
        upperQuery.substr(0, 7) == "UPDATE ") {

        std::string remaining = trim(query.substr(7));

        int firstSpace = (int)remaining.find(' ');

        if (firstSpace == -1) {
            return nullptr;
        }

        int primaryKey;

        if (!parseInteger(remaining.substr(0, firstSpace), primaryKey)) {
            return nullptr;
        }

        remaining = trim(remaining.substr(firstSpace + 1));

        int secondSpace = (int)remaining.find(' ');

        if (secondSpace == -1) {
            return nullptr;
        }

        std::string columnName = trim(remaining.substr(0, secondSpace));
        std::string newValue =
            removeQuotes(remaining.substr(secondSpace + 1));

        int columnIndex = table.getColumnIndex(columnName);

        if (columnIndex == -1 || newValue.empty()) {
            return nullptr;
        }

        return new UpdateQuery(primaryKey, columnIndex, newValue);
    }

    // DELETE command
    if (upperQuery.length() > 7 &&
        upperQuery.substr(0, 7) == "DELETE ") {

        int primaryKey;

        if (!parseInteger(query.substr(7), primaryKey)) {
            return nullptr;
        }

        return new DeleteQuery(primaryKey);
    }

    // Unknown or unsupported command.
    return nullptr;
}
