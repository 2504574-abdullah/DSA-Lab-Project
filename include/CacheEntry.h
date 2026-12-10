
#ifndef CACHEENTRY_H
#define CACHEENTRY_H

#include <string>
using namespace std;

class CacheEntry {
private:
    string key;
    string value;

public:
    CacheEntry() {
        key = "";
        value = "";
    }

    CacheEntry(const string& k, const string& v) {
        key = k;
        value = v;
    }

    string getKey() const {
        return key;
    }

    string getValue() const {
        return value;
    }

    void setValue(const string& v) {
        value = v;
    }
};

#endif
