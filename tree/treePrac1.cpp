#include <iostream>
#include <vector>
using namespace std;
struct node
{
    int data;
    node *right;
    node *left;
    node(int d, node *l, node *r) : data(d), left(l), right(r) {}
};

// let us do the insertion through the recursion
node *insert(node *cur, int val)
{
    if (cur == nullptr)
    {
        return new node(val, nullptr, nullptr);
    }

    if (val < cur->data)
    {
        cur->left = insert(cur->left, val);
    }

    if (val > cur->data)
    {
        cur->right = insert(cur->right, val);
    }
    return cur;
}