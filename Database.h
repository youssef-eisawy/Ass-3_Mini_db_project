#ifndef DATABASE_H
#define DATABASE_H

#include "Index.h"
#include <vector>
#include <string>

// Stores movie records and manages their indexes.
// All changes are applied to the indexes to keep them updated.
class Database
{
private:
    // Stores all movie records.
    std::vector<Record> rows;

    // Connects an indexed field to its index.
    struct NamedIndex
    {
        std::string field;
        Index *ptr;
    };

    std::vector<NamedIndex> indexes;

    // Find the position of a record using its ID.
    int findPosition(int id) const;

    // Find the index for a specific field.
    Index *findIndex(const std::string &field) const;

    // Display records using their IDs.
    void showIds(const std::vector<int> &ids) const;

    // Search records directly without using an index.
    std::vector<int> scanExact(
        const std::string &field,
        const std::string &value) const;

public:
    // Destructor.
    ~Database();

    // Load and save records.
    bool load(const std::string &path);
    bool save(const std::string &path) const;

    // Add, update, and remove records.
    bool add(const Record &r);

    bool update(
        int id,
        const std::string &field,
        const std::string &value);

    bool remove(int id);

    // Create and remove indexes.
    void createIndex(
        const std::string &kind,
        const std::string &field);

    void dropIndex(const std::string &field);

    // Search operations.
    void exact(
        const std::string &field,
        const std::string &value) const;

    void range(
        const std::string &field,
        double lo,
        double hi) const;

    // Sorting and finding minimum or maximum values.
    void sortBy(const std::string &field, bool asc) const;

    void extreme(const std::string &field, bool high) const;

    void top(
        const std::string &field,
        int k,
        bool high) const;

    // Search using two conditions.
    void combined(
        const std::string &f1,
        const std::string &v1,
        const std::string &f2,
        const std::string &v2) const;

    // Calculate statistics for matching records.
    void stats(
        const std::string &field,
        const std::string &condition,
        const std::string &value) const;

    // Display index information and performance results.
    void treeInfo(const std::string &field) const;

    void benchmark(
        const std::string &field,
        const std::string &value) const;

    // Display all records.
    void list() const;

    // Return the total number of records.
    int size() const
    {
        return (int)rows.size();
    }
};

#endif