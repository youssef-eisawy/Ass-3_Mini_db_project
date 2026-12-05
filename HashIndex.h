#ifndef HASH_INDEX_H
#define HASH_INDEX_H

#include "Index.h"
#include <vector>
#include <string>

// Hash table that uses separate chaining.
// Each key stores all record IDs that have the same value.
class HashIndex : public Index {
private:
    // Stores one key and its matching record IDs.
    struct Entry {
        std::string key;
        std::vector<int> ids;
        Entry* next;

        Entry(const std::string& k)
            : key(k), next(0) {}
    };

    // Main hash table.
    std::vector<Entry*> table;

    int used;
    std::string field;

    // Calculate the hash value for a key.
    unsigned long hashKey(const std::string& s) const;

    // Increase the size of the hash table.
    void resizeTable();

    // Get the key value from a record.
    std::string keyOf(const Record& r) const;

public:
    // Constructor and destructor.
    HashIndex(const std::string& f);
    ~HashIndex();

    // Add a record to the hash table.
    void insert(const Record& r);

    // Remove a record from the hash table.
    void erase(const Record& r);

    // Find records with an exact matching value.
    std::vector<int> exact(const std::string& value) const;

    // Find records within a numeric range.
    std::vector<int> range(double low, double high) const;

    // Return records in ascending or descending order.
    std::vector<int> ordered(bool ascending) const;

    // Return the index type.
    std::string kind() const {
        return "HASH";
    }
};

#endif