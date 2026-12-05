#ifndef INDEX_H
#define INDEX_H
#include "Record.h"
#include <vector>
#include <string>

// Common interface: the database talks to every index through these methods.
// Hash indexes return empty results for range/sort; the database then scans.
class Index {
public:
    virtual ~Index() {}
    virtual void insert(const Record& r)=0;
    virtual void erase(const Record& r)=0;
    virtual std::vector<int> exact(const std::string& value) const=0;
    virtual std::vector<int> range(double low,double high) const=0;
    virtual std::vector<int> ordered(bool ascending) const=0;
    virtual std::string kind() const=0;
};
#endif
