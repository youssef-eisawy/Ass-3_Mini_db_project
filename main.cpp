/*
CSCE 1101 - Fundamentals of Computing II | Assignment 3
BUILD YOUR OWN MINI DATABASE - MOVIES

TEAM:
Youssef Ahmed - AUC ID: 900231015
Abdallah Ibrahim - AUC ID: 900231237

DATASET: Movies. Fields: id, title, genre, director, year, rating, budget, gross.
SOURCE: data/movies.json of the public vega-datasets package, version 2.11.0
(BSD-3-Clause), University of Washington Interactive Data Lab:
https://github.com/vega/vega-datasets and https://www.npmjs.com/package/vega-datasets
The original source has 3,201 film rows. A converter is supplied in
 data/convert_movies.py to turn the original JSON into this project's pipe-delimited file.
AI USAGE LOG: AI was used to help collect/prepare the dataset and to assist with code
planning and implementation. The separate dataset-collection chat must be submitted
by the team if required by the course. Team members should verify data and code.

OVERVIEW: Database owns a vector of records and a list of Index pointers.
Index (abstract ADT)
   HashIndex: separate chaining, duplicate IDs per key, automatic resize
   AVLIndex: balanced numeric tree, duplicate IDs grouped at each key
Database -> Index* -> HashIndex / AVLIndex
A hash index supports exact matching efficiently. Range and ordered operations
are not efficient for a hash table, so Database uses a full scan when no AVL index
is available. An AVL index is numeric-only in this implementation.

QUERY LANGUAGE (quote text values containing spaces):
help                                      show all commands
list                                      display all records
find FIELD VALUE                          exact match
range FIELD LOW HIGH                      inclusive numeric range
min FIELD / max FIELD                     minimum or maximum
sort FIELD asc|desc                       sorted records
top FIELD K high|low                      K largest/smallest
where FIELD VALUE and FIELD VALUE         two exact conditions
stats NUMERIC_FIELD where FIELD VALUE     count and average
index hash|avl FIELD                      create index
drop FIELD                                remove index
tree FIELD                                AVL height, node count and small tree
bench FIELD VALUE                         compare indexed and full-scan exact search
add ID|TITLE|GENRE|DIRECTOR|YEAR|RATING|BUDGET|GROSS
update ID FIELD VALUE                     update one field
delete ID                                 delete record
save                                      save data/movies.csv
run FILE                                  execute command file
quit                                      exit

FEATURE MAP:
F1 data loading: Database::load; data/movies.csv; data/convert_movies.py
F2 CRUD/persistence: Database::add/update/remove/save
F3 ADT: Index.h; implementations in HashIndex and AVLIndex
F4 hash: HashIndex.h/.cpp
F5 AVL: AVLIndex.h/.cpp; height/node count via tree command
F6 index lifecycle/consistency: Database::createIndex/dropIndex and CRUD methods
F7 commands/parser: main.cpp; sample_commands.txt
F8 console UI: main.cpp and Database::showIds
F9 measurement: use index versus scan messages; extend timing in local tests if needed.

BUILD: g++ -std=c++11 main.cpp Record.cpp HashIndex.cpp AVLIndex.cpp Database.cpp -o mini_db
RUN from project folder: ./mini_db (Windows: mini_db.exe)

LIMITATIONS: fields are fixed; text values cannot contain '|'; range and sorting
require numeric fields; AVL index keys are numeric. Team names/IDs must be filled in.

AI USAGE: AI was used to help collect/prepare the dataset and to assist with code
planning and implementation. The separate dataset-collection chat will be submitted seperately.
*/
#include "Database.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include <vector>

static std::vector<std::string> words(const std::string &s)
{
  std::vector<std::string> v;
  std::string x;
  bool quote = false;
  for (size_t i = 0; i < s.size(); ++i)
  {
    char c = s[i];
    if (c == '"')
    {
      quote = !quote;
      continue;
    }
    if (c == ' ' && !quote)
    {
      if (!x.empty())
      {
        v.push_back(x);
        x.clear();
      }
    }
    else
      x += c;
  }
  if (!x.empty())
    v.push_back(x);
  return v;
}
static bool numberField(const std::string &f) { return f == "id" || f == "year" || f == "rating" || f == "budget" || f == "gross"; }
static void help() { std::cout << "Commands (text with spaces should be in quotes):\nhelp | list | find genre Comedy | range year 1990 2000 | min rating | max rating | sort rating desc\n top rating 5 high | where genre Comedy and director \"James Cameron\"\n stats rating where genre Comedy | index hash genre | index avl rating\n min FIELD | max FIELD | drop FIELD | tree FIELD | bench FIELD VALUE\n add 9001|New Film|Drama|A Director|2024|7.2|1000000|2000000\n update 9001 rating 8.1 | delete 9001 | save | run sample_commands.txt | quit\n"; }
static void execute(Database &db, const std::string &line, bool fromFile)
{
  std::vector<std::string> a = words(line);
  if (a.empty() || a[0][0] == '#')
    return;
  std::string c = a[0];
  if (c == "help")
    help();
  else if (c == "list")
    db.list();
  else if (c == "find" && a.size() == 3)
    db.exact(a[1], a[2]);
  else if (c == "range" && a.size() == 4)
    db.range(a[1], atof(a[2].c_str()), atof(a[3].c_str()));
  else if (c == "min" && a.size() == 2)
    db.extreme(a[1], false);
  else if (c == "max" && a.size() == 2)
    db.extreme(a[1], true);
  else if (c == "sort" && a.size() == 3 && (a[2] == "asc" || a[2] == "desc"))
    db.sortBy(a[1], a[2] == "asc");
  else if (c == "top" && a.size() == 4 && (a[3] == "high" || a[3] == "low"))
    db.top(a[1], atoi(a[2].c_str()), a[3] == "high");
  else if (c == "where" && a.size() == 6 && a[3] == "and")
    db.combined(a[1], a[2], a[4], a[5]);
  else if (c == "stats" && a.size() == 5 && a[2] == "where")
    db.stats(a[1], a[3], a[4]);
  else if (c == "index" && a.size() == 3)
    db.createIndex(a[1], a[2]);
  else if (c == "drop" && a.size() == 2)
    db.dropIndex(a[1]);
  else if (c == "tree" && a.size() == 2)
    db.treeInfo(a[1]);
  else if (c == "bench" && a.size() == 3)
    db.benchmark(a[1], a[2]);
  else if (c == "delete" && a.size() == 2)
  {
    if (!db.remove(atoi(a[1].c_str())))
      std::cout << "Record ID not found.\n";
  }
  else if (c == "update" && a.size() == 4)
  {
    if (!db.update(atoi(a[1].c_str()), a[2], a[3]))
      std::cout << "Update failed; check ID and field.\n";
  }
  else if (c == "add")
  {
    size_t p = line.find(' ');
    std::string rest = p == std::string::npos ? "" : line.substr(p + 1);
    std::vector<std::string> v;
    std::stringstream ss(rest);
    std::string t;
    while (std::getline(ss, t, '|'))
      v.push_back(t);
    if (v.size() != 8)
      std::cout << "Use add ID|TITLE|GENRE|DIRECTOR|YEAR|RATING|BUDGET|GROSS\n";
    else
    {
      Record r;
      r.id = atoi(v[0].c_str());
      r.title = v[1];
      r.genre = v[2];
      r.director = v[3];
      r.year = atof(v[4].c_str());
      r.rating = atof(v[5].c_str());
      r.budget = atof(v[6].c_str());
      r.gross = atof(v[7].c_str());
      std::cout << (db.add(r) ? "Record added.\n" : "ID already exists.\n");
    }
  }
  else if (c == "save")
    std::cout << (db.save("data/movies.csv") ? "Saved.\n" : "Could not save.\n");
  else if (c == "run" && a.size() == 2)
  {
    std::ifstream f(a[1].c_str());
    if (!f)
    {
      std::cout << "Cannot open command file.\n";
      return;
    }
    std::string q;
    while (std::getline(f, q))
      execute(db, q, true);
  }
  else if (c == "quit")
  {
    if (!fromFile)
      std::cout << "Goodbye.\n";
  }
  else
    std::cout << "Invalid command or arguments. Type help.\n";
}
int main()
{
  Database db;
  if (!db.load("data/movies.csv"))
  {
    std::cout << "Could not open data/movies.csv. Run from the project folder.\n";
    return 1;
  }
  std::cout << "Mini Movie Database loaded " << db.size() << " records. Type help.\n";
  std::string line;
  while (true)
  {
    std::cout << "db> ";
    if (!std::getline(std::cin, line))
      break;
    if (line == "quit")
      break;
    execute(db, line, false);
  }
  return 0;
}
