#ifndef AVL_INDEX_H
#define AVL_INDEX_H

#include "Index.h"

#include <vector>
#include <string>

// AVL node groups duplicate field values
// in one vector of record IDs.

class AVLIndex : public Index
{
private:
    // ==================== AVL Node ====================

    struct Node
    {
        double key;
        std::vector<int> ids;
        int height;

        Node *left;
        Node *right;

        Node(double k, int id)
            : key(k), height(1), left(0), right(0)
        {
            ids.push_back(id);
        }
    };

    // ==================== Private Attributes ====================

    Node *root;
    std::string field;
    int nodes;

    // ==================== Helper Functions ====================

    int h(Node *n) const;
    int balance(Node *n) const;

    // AVL rotations
    Node *rightRotate(Node *y);
    Node *leftRotate(Node *x);

    // Insert and remove nodes
    Node *add(Node *n, double key, int id);
    Node *remove(Node *n, double key, int id);

    // Find the minimum node
    Node *minNode(Node *n);

    // Tree management
    void destroy(Node *n);
    void printTree(Node *n, int depth) const;

    // Search and traversal helpers
    void collect(Node *n, bool asc, std::vector<int> &out) const;

    void rangeWalk(
        Node *n,
        double lo,
        double hi,
        std::vector<int> &out) const;

public:
    // ==================== Constructor / Destructor ====================

    AVLIndex(const std::string &f);
    ~AVLIndex();

    // ==================== Record Operations ====================

    void insert(const Record &r);
    void erase(const Record &r);

    // ==================== Search Operations ====================

    std::vector<int> exact(const std::string &value) const;

    std::vector<int> range(double low, double high) const;

    // ==================== Sorting Operations ====================

    std::vector<int> ordered(bool ascending) const;

    // ==================== Index Information ====================

    std::string kind() const
    {
        return "AVL";
    }

    int height() const;

    int nodeCount() const
    {
        return nodes;
    }

    void displayTree() const;
};

#endif