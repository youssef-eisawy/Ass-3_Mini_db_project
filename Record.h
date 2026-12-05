#ifndef RECORD_H
#define RECORD_H
#include <string>
#include <vector>

// One movie row. Numeric values are stored as doubles so the same code can
// index integer-like fields (year, votes) and decimal fields (rating).
struct Record {
    int id;
    std::string title, genre, director;
    double year, rating, budget, gross;
    std::string get(const std::string& field) const;
    double number(const std::string& field) const;
};
#endif
