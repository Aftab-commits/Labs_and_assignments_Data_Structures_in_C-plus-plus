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

node *search_recursive(int val, node *cur)
{
    // this will return the node with the mathcing value
    if (cur == nullptr)
    {
        return nullptr;
    }
    if (cur->data < val)
    {
        return search_recursive(val, cur->right);
    }
    if (cur->data > val)
    {
        return search_recursive(val, cur->left);
    }
    return cur;
}

node *search_iter(int val, node *cur)
{

    while (cur != nullptr && cur->data != val)
    {
        if (val > cur->data)
        {
            cur = cur->right;
        }
        else
        {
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

class stack
{
    int top = -1;
    vector<node *> arr;

public:
    int size = 0;
    void push(node *val)
    {
        arr.push_back(val);
        top++;
        size++;
    }
    node *pop()
    {

        if (size == 0)
        {
            return nullptr;
        }
        node *tmp = arr.back();
        arr.pop_back();
        return tmp;
    }
    int empty()
    {
        return arr.empty() ? 0 : 1;
    }
};

void st_load(stack &st, node *cur)
{
    while (cur != nullptr)
    {
        st.push(cur);
        cur = cur->left;
    }
}

void inorder_stack(node *cur)
{
    stack st;
    node *tmp;

    st_load(st, cur);

    while (st.empty() != 0)
    {
        tmp = st.pop();
        cout << tmp->data;
        cout << endl;
        st_load(st, tmp->right);
    }
}

void print_leaf(node *cur)
{
    if (cur == nullptr)
    {
        return;
    }
    if (cur->left == nullptr && cur->right == nullptr)
    {
        cout << cur->data << endl;
    }
    print_leaf(cur->left);
    print_leaf(cur->right);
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
    quee(){
        front = 0;
        rear = -1;
        cap = 10;
        size = 0;
        arr = new node*[cap];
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
        rear = size-1;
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
    // let me take some dummy data
    int arr[] = {32, 45, 2, 23, 33, 55, 25, 32};
    node *root = nullptr;
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++)
    {
        root = insert(root, arr[i]);
    }

    cout << "Level order through recursion: " << endl;
    level_order(root);

    // cout << "Pre order through recursion: " << endl;
    // preorder(root);
    // cout << endl
    //      << endl;

    // cout << "Inoroder through the stack: " << endl;
    // inorder_stack(root);
    // cout << endl
    //      << endl;

    // cout << "Inoroder through recursion: " << endl;
    // inorder(root);
    // cout << endl
    //      << endl;

    // cout << "Post order through recursion: " << endl;
    // postorder(root);
    // cout << endl
    //      << endl;

    // cout<<"Printing leafs thorugh recursion: "<<endl;
    // print_leaf(root);
    // cout << endl
    //      << endl;

    // int num = 32;
    // if(search_recursive(num,root) == nullptr){
    //     cout<<"The value "<<num<<" was not found in the tree."<<endl;
    // }
    // else{
    //     cout<<"The value "<<num<<" has been found."<<endl;
    // }
    // int num2 = 58;
    // if(search_iter(num2,root) == nullptr){
    //     cout<<"The value "<<num2<<" was not found in the tree."<<endl;
    // }
    // else{
    //     cout<<"The value "<<num2<<" has been found."<<endl;
    // }
}