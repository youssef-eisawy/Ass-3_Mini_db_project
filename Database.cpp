#include "Database.h"
#include "HashIndex.h"
#include "AVLIndex.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <ctime>

// ==================== Constructor / Destructor ====================

Database::~Database()
{
    for (size_t i = 0; i < indexes.size(); ++i)
    {
        delete indexes[i].ptr;
    }
}

// ==================== Helper Functions ====================

int Database::findPosition(int id) const
{
    for (size_t i = 0; i < rows.size(); ++i)
    {
        if (rows[i].id == id)
        {
            return (int)i;
        }
    }

    return -1;
}

Index *Database::findIndex(const std::string &f) const
{
    for (size_t i = 0; i < indexes.size(); ++i)
    {
        if (indexes[i].field == f)
        {
            return indexes[i].ptr;
        }
    }

    return 0;
}

static std::vector<std::string> split(const std::string &s, char d)
{
    std::vector<std::string> v;
    std::stringstream ss(s);
    std::string x;

    while (std::getline(ss, x, d))
    {
        v.push_back(x);
    }

    return v;
}

// ==================== File Operations ====================

bool Database::load(const std::string &p)
{
    std::ifstream in(p.c_str());

    if (!in)
    {
        return false;
    }

    std::string line;
    std::getline(in, line);

    while (std::getline(in, line))
    {
        std::vector<std::string> v = split(line, '|');

        if (v.size() != 8)
        {
            continue;
        }

        Record r;

        r.id = atoi(v[0].c_str());
        r.title = v[1];
        r.genre = v[2];
        r.director = v[3];
        r.year = atof(v[4].c_str());
        r.rating = atof(v[5].c_str());
        r.budget = atof(v[6].c_str());
        r.gross = atof(v[7].c_str());

        if (findPosition(r.id) < 0)
        {
            rows.push_back(r);
        }
    }

    return true;
}

bool Database::save(const std::string &p) const
{
    std::ofstream out(p.c_str());

    if (!out)
    {
        return false;
    }

    out << "id|title|genre|director|year|rating|budget|gross\n";

    for (size_t i = 0; i < rows.size(); ++i)
    {
        const Record &r = rows[i];

        out << r.id << '|'
            << r.title << '|'
            << r.genre << '|'
            << r.director << '|'
            << r.year << '|'
            << r.rating << '|'
            << r.budget << '|'
            << r.gross << '\n';
    }

    return true;
}

// ==================== Record Management ====================

bool Database::add(const Record &r)
{
    if (findPosition(r.id) >= 0)
    {
        return false;
    }

    rows.push_back(r);

    for (size_t i = 0; i < indexes.size(); ++i)
    {
        indexes[i].ptr->insert(r);
    }

    return true;
}

bool Database::update(int id, const std::string &f, const std::string &v)
{
    int p = findPosition(id);

    if (p < 0)
    {
        return false;
    }

    Record old = rows[p];

    for (size_t i = 0; i < indexes.size(); ++i)
    {
        indexes[i].ptr->erase(old);
    }

    if (f == "title")
    {
        rows[p].title = v;
    }
    else if (f == "genre")
    {
        rows[p].genre = v;
    }
    else if (f == "director")
    {
        rows[p].director = v;
    }
    else if (f == "year")
    {
        rows[p].year = atof(v.c_str());
    }
    else if (f == "rating")
    {
        rows[p].rating = atof(v.c_str());
    }
    else if (f == "budget")
    {
        rows[p].budget = atof(v.c_str());
    }
    else if (f == "gross")
    {
        rows[p].gross = atof(v.c_str());
    }
    else
    {
        for (size_t i = 0; i < indexes.size(); ++i)
        {
            indexes[i].ptr->insert(old);
        }

        return false;
    }

    for (size_t i = 0; i < indexes.size(); ++i)
    {
        indexes[i].ptr->insert(rows[p]);
    }

    return true;
}

bool Database::remove(int id)
{
    int p = findPosition(id);

    if (p < 0)
    {
        return false;
    }

    Record old = rows[p];

    for (size_t i = 0; i < indexes.size(); ++i)
    {
        indexes[i].ptr->erase(old);
    }

    rows.erase(rows.begin() + p);

    return true;
}

// ==================== Index Management ====================

void Database::createIndex(const std::string &k, const std::string &f)
{
    if (findIndex(f))
    {
        std::cout << "An index already exists on " << f << ".\n";
        return;
    }

    Index *x = 0;

    if (k == "hash")
    {
        x = new HashIndex(f);
    }
    else if (k == "avl" &&
             (f == "id" || f == "year" || f == "rating" ||
              f == "budget" || f == "gross"))
    {
        x = new AVLIndex(f);
    }
    else if (k == "avl")
    {
        std::cout << "AVL indexes require a numeric field.\n";
        return;
    }
    else
    {
        std::cout << "Index type must be hash or avl.\n";
        return;
    }

    for (size_t i = 0; i < rows.size(); ++i)
    {
        x->insert(rows[i]);
    }

    NamedIndex n;
    n.field = f;
    n.ptr = x;

    indexes.push_back(n);

    std::cout << k << " index created on " << f << ".\n";
}

void Database::dropIndex(const std::string &f)
{
    for (size_t i = 0; i < indexes.size(); ++i)
    {
        if (indexes[i].field == f)
        {
            delete indexes[i].ptr;
            indexes.erase(indexes.begin() + i);

            std::cout << "Index removed.\n";
            return;
        }
    }

    std::cout << "No index on that field.\n";
}

// ==================== Search Operations ====================

std::vector<int> Database::scanExact(
    const std::string &f,
    const std::string &v) const
{
    std::vector<int> o;

    for (size_t i = 0; i < rows.size(); ++i)
    {
        if ((f == "id" || f == "year" || f == "rating" ||
             f == "budget" || f == "gross")
                ? rows[i].number(f) == atof(v.c_str())
                : rows[i].get(f) == v)
        {
            o.push_back(rows[i].id);
        }
    }

    return o;
}

void Database::exact(const std::string &f, const std::string &v) const
{
    Index *x = findIndex(f);
    std::vector<int> ids;

    if (x && x->kind() == "HASH")
    {
        ids = x->exact(v);
        std::cout << "Method: HASH index\n";
    }
    else if (x)
    {
        ids = x->exact(v);
        std::cout << "Method: AVL index\n";
    }
    else
    {
        ids = scanExact(f, v);
        std::cout << "Method: full scan\n";
    }

    showIds(ids);
}

void Database::range(const std::string &f, double lo, double hi) const
{
    Index *x = findIndex(f);
    std::vector<int> ids;

    if (x && x->kind() == "AVL")
    {
        ids = x->range(lo, hi);
        std::cout << "Method: AVL index\n";
    }
    else
    {
        for (size_t i = 0; i < rows.size(); ++i)
        {
            if (rows[i].number(f) >= lo &&
                rows[i].number(f) <= hi)
            {
                ids.push_back(rows[i].id);
            }
        }

        std::cout << "Method: full scan (no AVL range index)\n";
    }

    showIds(ids);
}

// ==================== Sorting Operations ====================

void Database::sortBy(const std::string &f, bool asc) const
{
    Index *x = findIndex(f);
    std::vector<int> ids;

    if (x && x->kind() == "AVL")
    {
        ids = x->ordered(asc);
        std::cout << "Method: AVL index\n";
    }
    else
    {
        for (size_t i = 0; i < rows.size(); ++i)
        {
            ids.push_back(rows[i].id);
        }

        for (size_t i = 1; i < ids.size(); ++i)
        {
            int key = ids[i];
            int j = (int)i - 1;

            while (j >= 0)
            {
                int a = findPosition(ids[j]);
                int b = findPosition(key);

                bool move = asc
                                ? rows[a].number(f) > rows[b].number(f)
                                : rows[a].number(f) < rows[b].number(f);

                if (!move)
                {
                    break;
                }

                ids[j + 1] = ids[j];
                --j;
            }

            ids[j + 1] = key;
        }

        std::cout << "Method: full scan + insertion sort\n";
    }

    showIds(ids);
}

// ==================== Extreme Value Operations ====================

void Database::extreme(const std::string &f, bool high) const
{
    Index *x = findIndex(f);

    if (x && x->kind() == "AVL")
    {
        std::vector<int> ids = x->ordered(!high);

        if (ids.size() > 1)
        {
            ids.resize(1);
        }

        std::cout << "Method: AVL index\n";
        showIds(ids);
    }
    else
    {
        if (rows.empty())
        {
            std::cout << "No records.\n";
            return;
        }

        int best = 0;

        for (size_t i = 1; i < rows.size(); ++i)
        {
            if (high
                    ? rows[i].number(f) > rows[best].number(f)
                    : rows[i].number(f) < rows[best].number(f))
            {
                best = (int)i;
            }
        }

        std::vector<int> ids(1, rows[best].id);

        std::cout << "Method: full scan\n";
        showIds(ids);
    }
}

void Database::top(const std::string &f, int k, bool high) const
{
    if (k < 1)
    {
        std::cout << "k must be positive.\n";
        return;
    }

    Index *x = findIndex(f);
    std::vector<int> ids;

    if (x && x->kind() == "AVL")
    {
        ids = x->ordered(!high);
        std::cout << "Method: AVL index\n";
    }
    else
    {
        for (size_t i = 0; i < rows.size(); ++i)
        {
            ids.push_back(rows[i].id);
        }

        for (size_t i = 1; i < ids.size(); ++i)
        {
            int key = ids[i];
            int j = (int)i - 1;

            while (j >= 0)
            {
                int a = findPosition(ids[j]);
                int b = findPosition(key);

                bool move = high
                                ? rows[a].number(f) < rows[b].number(f)
                                : rows[a].number(f) > rows[b].number(f);

                if (!move)
                {
                    break;
                }

                ids[j + 1] = ids[j];
                --j;
            }

            ids[j + 1] = key;
        }

        std::cout << "Method: full scan + insertion sort\n";
    }

    if ((int)ids.size() > k)
    {
        ids.resize(k);
    }

    showIds(ids);
}

// ==================== Combined Search ====================

void Database::combined(
    const std::string &a,
    const std::string &av,
    const std::string &b,
    const std::string &bv) const
{
    Index *x = findIndex(a);
    std::vector<int> cand;

    if (x && x->kind() == "HASH")
    {
        cand = x->exact(av);
        std::cout << "Method: HASH index + scan for second condition\n";
    }
    else
    {
        cand = scanExact(a, av);
        std::cout << "Method: full scan\n";
    }

    std::vector<int> out;

    for (size_t i = 0; i < cand.size(); ++i)
    {
        int p = findPosition(cand[i]);

        if (p >= 0 && rows[p].get(b) == bv)
        {
            out.push_back(cand[i]);
        }
    }

    showIds(out);
}

// ==================== Statistics ====================

void Database::stats(
    const std::string &f,
    const std::string &c,
    const std::string &v) const
{
    std::vector<int> ids = scanExact(c, v);

    double sum = 0;
    int count = 0;

    for (size_t i = 0; i < ids.size(); ++i)
    {
        int p = findPosition(ids[i]);

        if (p >= 0)
        {
            sum += rows[p].number(f);
            ++count;
        }
    }

    std::cout << "Method: full scan for condition\n"
              << "Count: " << count << "\n"
              << "Average " << f << ": "
              << (count ? sum / count : 0) << "\n";
}

// ==================== AVL Tree Information ====================

void Database::treeInfo(const std::string &f) const
{
    Index *x = findIndex(f);
    AVLIndex *a = dynamic_cast<AVLIndex *>(x);

    if (!a)
    {
        std::cout << "No AVL index on " << f << ".\n";
        return;
    }

    std::cout << "AVL height: " << a->height()
              << ", nodes: " << a->nodeCount() << "\n";

    a->displayTree();
}

// ==================== Display Records ====================

void Database::showIds(const std::vector<int> &ids) const
{
    std::cout << "ID | Title | Genre | Director | Year | Rating | Budget | Gross\n";

    for (size_t j = 0; j < ids.size(); ++j)
    {
        int p = findPosition(ids[j]);

        if (p < 0)
        {
            continue;
        }

        const Record &r = rows[p];

        std::cout << r.id << " | " << r.title << " | " << r.genre << " | " << r.director << " | " << r.year << " | " << r.rating << " | " << r.budget << " | " << r.gross << "\n";
    }

    std::cout << ids.size() << " record(s).\n";
}

void Database::list() const
{
    std::vector<int> ids;

    for (size_t i = 0; i < rows.size(); ++i)
    {
        ids.push_back(rows[i].id);
    }

    showIds(ids);
}

// ==================== Benchmark ====================

void Database::benchmark(const std::string &f, const std::string &v) const
{
    Index *x = findIndex(f);

    if (!x)
    {
        std::cout << "Create an index on this field first.\n";
        return;
    }

    volatile size_t total = 0;
    const int repeats = 2000;

    clock_t start = clock();

    for (int i = 0; i < repeats; ++i)
    {
        total += scanExact(f, v).size();
    }

    clock_t scanTime = clock() - start;

    start = clock();

    for (int i = 0; i < repeats; ++i)
    {
        total += x->exact(v).size();
    }

    clock_t indexTime = clock() - start;

    double a = 1000.0 * scanTime / CLOCKS_PER_SEC;
    double b = 1000.0 * indexTime / CLOCKS_PER_SEC;

    std::cout << "Benchmark (" << repeats << " exact queries):\n"
              << "Full scan: " << a << " ms\n"
              << "Index: " << b << " ms\n"
              << "Speedup: " << (b > 0 ? a / b : 0) << "x\n";

    (void)total;
}