// i would be making the basic functionalities of the avl tree here
#include <iostream>
using namespace std;

struct node
{
    int data;
    node *left;
    node *right;
    int height;
    node(int d, node *l, node *r) : data(d), left(l), right(r), height(0) {}
};

int getHeight(node *cur)
{
    // this will return the height of the node
    if (cur == nullptr)
    {
        return -1;
    }
    else
    {
        return cur->height;
    }
}

node* leftRotate(node * root){

    node* tmpr = root->right;
    node * tmp = tmpr->left;
    tmpr->left = root;
    root->right = tmp;
    // now we have to update the heights too as the root has been changed
    tmpr->height = max(getHeight(tmpr->right),getHeight(tmpr->left))+1;
    root->height = max(getHeight(root->left),getHeight(root->right))+1;
    return tmpr;
}

node * rotateRight(node * root){
    node * tmpl = root->left;
    node * tmp = tmpl->right;
    tmpl->right = root;
    root->left = tmp;
    tmpl->height = max(getHeight(tmpl->right),getHeight(tmpl->left))+1;
    root->height = max(getHeight(root->right),getHeight(root->left))+1;
    return tmpl;
}

int balance(node *cur)
{
    return (getHeight(cur->left) - getHeight(cur->right));
}

node * insert(node * cur, int data){
    if(cur == nullptr){
        return new node(data,nullptr,nullptr);
    }

    if(data<cur->data){
        cur->left = insert(cur->left,data);
    }
    if(data>cur->data){
        cur->right = insert(cur->right,data);
    }

    if(balance(cur) == 2){
        //insertion at the left one
        if(balance(cur->left)<0){
            // this is the LR case:
            cur->left = leftRotate(cur->left);
            cur = rotateRight(cur);
        }
        else{
            // this is the LL case
            cur = rotateRight(cur);
        }
    }
    if(balance(cur) == -2){
        // insertion happened at the right one:
        if(balance(cur->right)>0){
            // this is the RL case:
            cur->right = rotateRight(cur->right);
            cur = leftRotate(cur);
        }
        else{
            cur = leftRotate(cur);
        }
    }

    cur->height = max(getHeight(cur->left),getHeight(cur->right))+1;

    return cur;
}

node *findMin(node *cur)
{
    while (cur->left != nullptr)
    {
        cur = cur->left;
    }
    return cur;
}

node *rem(node *root, int data)
{
    if (root == nullptr)
    {
        return nullptr; // not found
    }

    if (data < root->data)
    {
        root->left = rem(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = rem(root->right, data);
    }
    else
    {
        // 0 or 1 child
        if (root->left == nullptr || root->right == nullptr)
        {
            node *child = (root->left != nullptr) ? root->left : root->right;
            delete root;
            return child;
        }

        // 2 children
        node *succ = findMin(root->right);
        root->data = succ->data;
        root->right = rem(root->right, succ->data);
    }

    root->height = max(getHeight(root->left), getHeight(root->right)) + 1;

    if (balance(root) == 2)
    {
        if (balance(root->left) < 0)         
        {
            root->left = leftRotate(root->left);
        }
        root = rotateRight(root);            
    }
    else if (balance(root) == -2)
    {
        if (balance(root->right) > 0)       
        {
            root->right = rotateRight(root->right);
        }
        root = leftRotate(root);             
    }
    return root;
}
// i have to be making a quee for the level order traversal
class quee
{
    int front;
    int rear;
    node **arr;
    int cap;
    int size;

    // i will be making a circular quee with a array that is resizeable

public:
    quee()
    {
        front = 0;
        rear = -1;
        cap = 10;
        size = 0;
        arr = new node *[cap];
    }
    void resize()
    {
        if (size != cap)
        {
            return;
        }
        cap = cap * 2;
        node **data = new node *[cap];
        for (int i = 0; i < size; i++)
        {
            data[i] = arr[(front + i) % size];
        }
        delete[] arr;
        arr = data;
        front = 0;
        rear = size - 1;
    }

    void enquee(node *d)
    {
        if (size == cap)
        {
            resize();
        }
        rear = (rear + 1) % cap;
        arr[rear] = d;
        size++;
    }
    node *dequee()
    {
        if (size == 0)
        {
            return nullptr;
        }
        node *tmp = arr[front];
        front = (front + 1) % cap;
        size--;
        return tmp;
    }

    int empty()
    {
        if (size == 0)
        {
            return 0;
        }
        return 1;
    }
};

void level_order(node *cur)
{
    // this will traverse the tree from left to the right
    quee q;
    q.enquee(cur);
    node *tmp;
    while (q.empty() != 0)
    {
        tmp = q.dequee();
        if (tmp != nullptr)
        {
            cout << tmp->data << endl;
            q.enquee(tmp->left);
            q.enquee(tmp->right);
        }
    }
}

int main()
{

    node *root = insert(nullptr, 10);

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 60);
    root = insert(root, 70);
    root = insert(root, 80);
    root = rem(root, 50);
    root = rem(root, 40);
    int val = balance(root);

    cout<<"The current balance of the tree is: "<< val<<endl;
    cout<<"The level order traversal is: "<<endl;
    level_order(root);
}