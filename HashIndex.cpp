#include "HashIndex.h"
#include <cstdlib>

// Create a hash table with an initial size of 17.
HashIndex::HashIndex(const std::string &f)
    : table(17, 0), used(0), field(f)
{
}

// Free all memory used by the hash table.
HashIndex::~HashIndex()
{
    for (size_t i = 0; i < table.size(); ++i)
    {
        Entry *p = table[i];

        while (p)
        {
            Entry *next = p->next;
            delete p;
            p = next;
        }
    }
}

// Calculate the hash value for a string.
unsigned long HashIndex::hashKey(const std::string &s) const
{
    unsigned long h = 5381;

    for (size_t i = 0; i < s.size(); ++i)
    {
        h = ((h << 5) + h) + (unsigned char)s[i];
    }

    return h;
}

// Get the value of the indexed field from a record.
std::string HashIndex::keyOf(const Record &r) const
{
    return r.get(field);
}

// Increase the table size when it becomes too full.
void HashIndex::resizeTable()
{
    std::vector<Entry *> old = table;

    table.assign(old.size() * 2 + 1, 0);
    used = 0;

    // Move all existing entries into the larger table.
    for (size_t i = 0; i < old.size(); ++i)
    {
        Entry *p = old[i];

        while (p)
        {
            Entry *next = p->next;

            size_t b = hashKey(p->key) % table.size();

            p->next = table[b];
            table[b] = p;

            ++used;
            p = next;
        }
    }
}

// Add a record to the hash table.
void HashIndex::insert(const Record &r)
{
    std::string k = keyOf(r);
    size_t b = hashKey(k) % table.size();

    Entry *p = table[b];

    // Check if the key already exists.
    while (p)
    {
        if (p->key == k)
        {
            p->ids.push_back(r.id);
            return;
        }

        p = p->next;
    }

    // Create a new entry if the key does not exist.
    Entry *e = new Entry(k);

    e->ids.push_back(r.id);
    e->next = table[b];
    table[b] = e;

    ++used;

    // Resize the table if it is more than 75% full.
    if (used * 4 > table.size() * 3)
    {
        resizeTable();
    }
}

// Remove a record from the hash table.
void HashIndex::erase(const Record &r)
{
    std::string k = keyOf(r);
    size_t b = hashKey(k) % table.size();

    Entry *p = table[b];
    Entry *prev = 0;

    while (p)
    {
        if (p->key == k)
        {

            // Remove the record ID from the entry.
            for (size_t i = 0; i < p->ids.size(); ++i)
            {
                if (p->ids[i] == r.id)
                {
                    p->ids.erase(p->ids.begin() + i);
                    break;
                }
            }

            // Delete the entry if it has no IDs left.
            if (p->ids.empty())
            {
                if (prev)
                {
                    prev->next = p->next;
                }
                else
                {
                    table[b] = p->next;
                }

                delete p;
                --used;
            }

            return;
        }

        prev = p;
        p = p->next;
    }
}

// Find records with an exact matching value.
std::vector<int> HashIndex::exact(
    const std::string &value) const
{
    std::string v = value;

    // Convert numeric values into the same format used by the keys.
    if (field == "id" || field == "year" ||
        field == "rating" || field == "budget" ||
        field == "gross")
    {
        v = std::to_string(atof(value.c_str()));
    }

    size_t b = hashKey(v) % table.size();
    Entry *p = table[b];

    while (p)
    {
        if (p->key == v)
        {
            return p->ids;
        }

        p = p->next;
    }

    return std::vector<int>();
}

// Hash indexes do not support range searches.
std::vector<int> HashIndex::range(double, double) const
{
    return std::vector<int>();
}

// Hash indexes do not support ordered results.
std::vector<int> HashIndex::ordered(bool) const
{
    return std::vector<int>();
}