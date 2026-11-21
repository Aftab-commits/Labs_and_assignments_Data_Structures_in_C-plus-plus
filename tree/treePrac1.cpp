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

node * search_recursive(int val, node * cur){
    // this will return the node with the mathcing value
    if(cur == nullptr){
        return nullptr;
    }
    if(cur->data<val){
        return search_recursive(val,cur->right);
    }
    if(cur->data>val){
        return search_recursive(val,cur->left);
    }
    return cur;
}

node * search_iter(int val, node * cur){

    while(cur != nullptr && cur->data != val){
        if(val>cur->data){
            cur = cur->right;
        }
        else{
            cur = cur->left;
        }
    }
    return cur;
}

void inorder(node *cur)
{
    // this will display the tree in the inorder traversal
    if (cur == nullptr)
    {
        return;
    }

    inorder(cur->left);
    cout << cur->data << endl;
    inorder(cur->right);
}

void preorder(node *cur)
{
    // this will display the tree in the preorder traversal
    if (cur == nullptr)
    {
        return;
    }

    cout << cur->data << endl;
    preorder(cur->left);
    preorder(cur->right);
}
void postorder(node *cur)
{
    // this will display the tree in the postorder traversal
    if (cur == nullptr)
    {
        return;
    }

    postorder(cur->left);
    postorder(cur->right);
    cout << cur->data << endl;
}