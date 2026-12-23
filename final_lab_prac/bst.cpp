#include <iostream>
using namespace std;

struct node
{
    int data;
    int height;
    node *left;
    node *right;
    node(int d, node *l, node *r) : data(d), height(0), left(l), right(r) {}
};

int get_height(node *cur)
{
    if (cur == nullptr)
    {
        return -1;
    }
    else
    {
        return cur->height;
    }
}
void updat_height(node *root)
{
    root->height = max(get_height(root->right), get_height(root->left)) + 1;
}

node * rotate_left(node * cur){
    node * new_root = cur->right;
    node * tmp_r = new_root->left;
    new_root->left = cur;
    cur->right = tmp_r;

    updat_height(cur);
    updat_height(new_root);

    return new_root;
}

node * rotate_right(node * cur){
    // it will rotate, give new height and then allso return the node
    node * new_root = cur->left;
    node * tmp_l = new_root->right;
    new_root->right = cur;
    cur->left = tmp_l;

    updat_height(cur);
    updat_height(new_root);

    return new_root;
}

node *avl_check(node *cur)
{
    int bal = balace(cur);
    if (bal > -2 && bal < 2)
    {
        return cur; // satisfied
    }
    if (bal == 2)
    {
        if (balace(cur->left) < 0)
        {
            cur->left = rotate_left(cur->left);
            cur = rotate_right(cur);
        }
        else
        {
            cur = rotate_right(cur);
        }
        return cur;
    }
    if(bal == -2){
        if(balace(cur->right) > 0){
            cur->right = rotate_right(cur->right);
            cur = rotate_left(cur);
        }
        else{
            cur = rotate_left(cur);
        }
        return cur;
    }
}

node *insert(node *root, int data)
{
    if (root == nullptr)
    {
        return new node(data, nullptr, nullptr);
    }

    if (data < root->data)
    {
        root->left = insert(root->left, data);
    }
    if (data > root->data)
    {
        root->right = insert(root->right, data);
    }
    root->height = max(get_height(root->right), get_height(root->left)) + 1;
    return avl_check(root);
}

int balace(node *root)
{
    return get_height(root->left) - get_height(root->right);
}

node *find_min_large(node *root)
{
    node *cur = root->right;
    while (cur->left != nullptr)
    {
        cur = cur->left;
    }
    return cur;
}

node *rem(node *cur, int data)
{
    if (cur == nullptr)
    {
        return nullptr;
    }
    if (data < cur->data)
    {
        cur->left = rem(cur->left, data);
    }
    else if (data > cur->data)
    {
        cur->right = rem(cur->right, data);
    }

    else
    {
        // matched
        node *tmp;
        if (cur->right == nullptr && cur->left == nullptr)
        {
            tmp = cur;
            cur = nullptr;
            delete tmp;
        }
        else if (cur->left == nullptr)
        {
            tmp = cur->right;
            cur = cur->right;
            delete tmp;
        }
        else if (cur->right == nullptr)
        {
            tmp = cur->left;
            cur = cur->left;
            delete tmp;
        }
        else
        {
            // both child are not null
            node *replace = find_min_large(cur);
            int temp = cur->data;
            cur->data = replace->data;
            replace->data = temp;

            cur->right = rem(cur->right, replace->data);
        }
    }
    if (cur == nullptr)
        return nullptr;
    updat_height(cur);
    return avl_check(cur);
}

void pre_order(node *cur)
{
    if (cur == nullptr)
    {
        return;
    }
    cout << cur->data << endl;
    pre_order(cur->left);
    pre_order(cur->right);
}
void in_order(node *cur)
{
    if (cur == nullptr)
    {
        return;
    }

    in_order(cur->left);
    cout << cur->data << endl;
    in_order(cur->right);
}
void post_order(node *cur)
{
    if (cur == nullptr)
    {
        return;
    }

    post_order(cur->left);
    post_order(cur->right);
    cout << cur->data << endl;
}

int main()
{
}