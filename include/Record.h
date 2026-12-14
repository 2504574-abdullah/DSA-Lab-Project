#ifndef RECORD_H
#define RECORD_H

#include <string>

class Record {
private:
    std::string* fields;
    int fieldCount;
public:
    explicit Record(int count = 0) : fieldCount(count < 0 ? 0 : count) {
        fields = fieldCount ? new std::string[fieldCount] : nullptr;
    }
    Record(const Record& other) : fieldCount(other.fieldCount) {
        fields = fieldCount ? new std::string[fieldCount] : nullptr;
        for (int i = 0; i < fieldCount; i++) fields[i] = other.fields[i];
    }
    Record& operator=(const Record& other) {
        if (this == &other) return *this;
        std::string* replacement = other.fieldCount ? new std::string[other.fieldCount] : nullptr;
        for (int i = 0; i < other.fieldCount; i++) replacement[i] = other.fields[i];
        delete[] fields;
        fields = replacement;
        fieldCount = other.fieldCount;
        return *this;
    }
    ~Record() { delete[] fields; }

    int getFieldCount() const { return fieldCount; }
    std::string getField(int index) const {
        if (index < 0 || index >= fieldCount) return "";
        return fields[index];
    }
    void setField(int index, const std::string& value) {
        if (index >= 0 && index < fieldCount) fields[index] = value;
    }

    // The file format uses | between fields. Table validation rejects | in values.
    std::string toLine() const {
        std::string line;
        for (int i = 0; i < fieldCount; i++) {
            if (i) line += '|';
            line += fields[i];
        }
        return line;
    }

    bool fromLine(const std::string& line) {
        int count = 1;
        for (int i = 0; i < (int)line.length(); i++) if (line[i] == '|') count++;
        std::string* replacement = new std::string[count];
        int field = 0;
        int start = 0;
        for (int i = 0; i <= (int)line.length(); i++) {
            if (i == (int)line.length() || line[i] == '|') {
                replacement[field++] = line.substr(start, i - start);
                start = i + 1;
            }
        }
        delete[] fields;
        fields = replacement;
        fieldCount = count;
        return true;
    }
};

#endif
