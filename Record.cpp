#include "Record.h"
#include <sstream>
#include <stdexcept>
std::string Record::get(const std::string& f) const {
    if(f=="id") return std::to_string(id);
    if(f=="title") return title; if(f=="genre") return genre;
    if(f=="director") return director;
    if(f=="year" || f=="rating" || f=="budget" || f=="gross") return std::to_string(number(f));
    return "";
}
double Record::number(const std::string& f) const {
    if(f=="id") return id; if(f=="year") return year; if(f=="rating") return rating;
    if(f=="budget") return budget; if(f=="gross") return gross;
    return 0;
}
