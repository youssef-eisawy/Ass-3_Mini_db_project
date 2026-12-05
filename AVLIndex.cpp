#include "AVLIndex.h"

#include <cstdlib>
#include <iostream>

// ==================== Constructor / Destructor ====================

AVLIndex::AVLIndex(const std::string &f)
    : root(0), field(f), nodes(0)
{
}

AVLIndex::~AVLIndex()
{
    destroy(root);
}

// ==================== Tree Management ====================

void AVLIndex::destroy(Node *n)
{
    if (!n)
    {
        return;
    }

    destroy(n->left);
    destroy(n->right);

    delete n;
}

int AVLIndex::h(Node *n) const
{
    return n ? n->height : 0;
}

int AVLIndex::height() const
{
    return h(root);
}

int AVLIndex::balance(Node *n) const
{
    return n ? h(n->left) - h(n->right) : 0;
}

// ==================== AVL Rotations ====================

AVLIndex::Node *AVLIndex::rightRotate(Node *y)
{
    Node *x = y->left;
    Node *t = x->right;

    x->right = y;
    y->left = t;

    y->height = 1 + (h(y->left) > h(y->right)
                         ? h(y->left)
                         : h(y->right));

    x->height = 1 + (h(x->left) > h(x->right)
                         ? h(x->left)
                         : h(x->right));

    return x;
}

AVLIndex::Node *AVLIndex::leftRotate(Node *x)
{
    Node *y = x->right;
    Node *t = y->left;

    y->left = x;
    x->right = t;

    x->height = 1 + (h(x->left) > h(x->right)
                         ? h(x->left)
                         : h(x->right));

    y->height = 1 + (h(y->left) > h(y->right)
                         ? h(y->left)
                         : h(y->right));

    return y;
}

// ==================== Insertion ====================

AVLIndex::Node *AVLIndex::add(Node *n, double k, int id)
{
    if (!n)
    {
        ++nodes;
        return new Node(k, id);
    }

    if (k < n->key)
    {
        n->left = add(n->left, k, id);
    }
    else if (k > n->key)
    {
        n->right = add(n->right, k, id);
    }
    else
    {
        n->ids.push_back(id);
        return n;
    }

    n->height = 1 + (h(n->left) > h(n->right)
                         ? h(n->left)
                         : h(n->right));

    int b = balance(n);

    // Left Left Case
    if (b > 1 && k < n->left->key)
    {
        return rightRotate(n);
    }

    // Right Right Case
    if (b < -1 && k > n->right->key)
    {
        return leftRotate(n);
    }

    // Left Right Case
    if (b > 1 && k > n->left->key)
    {
        n->left = leftRotate(n->left);
        return rightRotate(n);
    }

    // Right Left Case
    if (b < -1 && k < n->right->key)
    {
        n->right = rightRotate(n->right);
        return leftRotate(n);
    }

    return n;
}

// ==================== Deletion ====================

AVLIndex::Node *AVLIndex::minNode(Node *n)
{
    while (n && n->left)
    {
        n = n->left;
    }

    return n;
}

AVLIndex::Node *AVLIndex::remove(Node *n, double k, int id)
{
    if (!n)
    {
        return n;
    }

    if (k < n->key)
    {
        n->left = remove(n->left, k, id);
    }
    else if (k > n->key)
    {
        n->right = remove(n->right, k, id);
    }
    else
    {
        // Remove the record ID from the node
        for (size_t i = 0; i < n->ids.size(); ++i)
        {
            if (n->ids[i] == id)
            {
                n->ids.erase(n->ids.begin() + i);
                break;
            }
        }

        // Keep the node if it still contains record IDs
        if (!n->ids.empty())
        {
            return n;
        }

        // Node has zero or one child
        if (!n->left || !n->right)
        {
            Node *t = n->left ? n->left : n->right;

            if (!t)
            {
                delete n;
                --nodes;
                return 0;
            }
            else
            {
                Node *old = n;
                n = t;

                delete old;
                --nodes;
            }
        }
        else
        {
            // Node has two children
            Node *t = minNode(n->right);

            n->key = t->key;
            n->ids = t->ids;

            int moved = t->ids[0];

            for (size_t i = 0; i < t->ids.size(); ++i)
            {
                n->right = remove(n->right, t->key, t->ids[i]);
            }

            (void)moved;
        }
    }

    if (!n)
    {
        return n;
    }

    // Update node height
    n->height = 1 + (h(n->left) > h(n->right)
                         ? h(n->left)
                         : h(n->right));

    int b = balance(n);

    // Left Left Case
    if (b > 1 && balance(n->left) >= 0)
    {
        return rightRotate(n);
    }

    // Left Right Case
    if (b > 1 && balance(n->left) < 0)
    {
        n->left = leftRotate(n->left);
        return rightRotate(n);
    }

    // Right Right Case
    if (b < -1 && balance(n->right) <= 0)
    {
        return leftRotate(n);
    }

    // Right Left Case
    if (b < -1 && balance(n->right) > 0)
    {
        n->right = rightRotate(n->right);
        return leftRotate(n);
    }

    return n;
}

// ==================== Public Record Operations ====================

void AVLIndex::insert(const Record &r)
{
    root = add(root, r.number(field), r.id);
}

void AVLIndex::erase(const Record &r)
{
    root = remove(root, r.number(field), r.id);
}

// ==================== Exact Search ====================

std::vector<int> AVLIndex::exact(const std::string &v) const
{
    double k = atof(v.c_str());
    Node *n = root;

    while (n)
    {
        if (k == n->key)
        {
            return n->ids;
        }

        n = k < n->key ? n->left : n->right;
    }

    return std::vector<int>();
}

// ==================== Range Search ====================

void AVLIndex::rangeWalk(
    Node *n,
    double lo,
    double hi,
    std::vector<int> &o) const
{
    if (!n)
    {
        return;
    }

    if (n->key > lo)
    {
        rangeWalk(n->left, lo, hi, o);
    }

    if (n->key >= lo && n->key <= hi)
    {
        for (size_t i = 0; i < n->ids.size(); ++i)
        {
            o.push_back(n->ids[i]);
        }
    }

    if (n->key < hi)
    {
        rangeWalk(n->right, lo, hi, o);
    }
}

std::vector<int> AVLIndex::range(double lo, double hi) const
{
    std::vector<int> o;

    rangeWalk(root, lo, hi, o);

    return o;
}

// ==================== Ordered Traversal ====================

void AVLIndex::collect(
    Node *n,
    bool asc,
    std::vector<int> &o) const
{
    if (!n)
    {
        return;
    }

    if (asc)
    {
        collect(n->left, asc, o);

        for (size_t i = 0; i < n->ids.size(); ++i)
        {
            o.push_back(n->ids[i]);
        }

        collect(n->right, asc, o);
    }
    else
    {
        collect(n->right, asc, o);

        for (size_t i = 0; i < n->ids.size(); ++i)
        {
            o.push_back(n->ids[i]);
        }

        collect(n->left, asc, o);
    }
}

std::vector<int> AVLIndex::ordered(bool a) const
{
    std::vector<int> o;

    collect(root, a, o);

    return o;
}

// ==================== Tree Display ====================

void AVLIndex::printTree(Node *n, int depth) const
{
    if (!n)
    {
        return;
    }

    printTree(n->right, depth + 1);

    for (int i = 0; i < depth; ++i)
    {
        std::cout << "    ";
    }

    std::cout << n->key << " ("
              << n->ids.size() << ")\n";

    printTree(n->left, depth + 1);
}

void AVLIndex::displayTree() const
{
    if (nodes > 30)
    {
        std::cout << "Tree has more than 30 nodes; structure hidden.\n";
        return;
    }

    printTree(root, 0);
}