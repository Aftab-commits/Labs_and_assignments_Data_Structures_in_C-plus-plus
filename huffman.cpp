// it will be implemeted using heap
#include <iostream>
#include<string>
using namespace std;

// i would be making a max heap

struct node
{
    char data;
    int freq;
    node *left;
    node *right;
    node(char d, int f, node *l, node *r) : data(d), freq(f), left(l), right(r)
    {
    }
};
class heap
{
    node **arr;
    int cap;
    int size;

public:
    heap(int c)
    {
        cap = c;
        size = 0;
        arr = new node *[cap];
    }

    void swap_arr(int ind1, int ind2)
    {
        node *tmp = arr[ind1];
        arr[ind1] = arr[ind2];
        arr[ind2] = tmp;
    }
    // this is a min heap
    void heapify_up(int ind)
    {
        if (ind == 0)
        {
            return;
        }
        int parent = (ind - 1) / 2;
        if (parent >= 0 && arr[parent]->freq > arr[ind]->freq)
        {
            swap_arr(parent, ind);
        }
        heapify_up(parent);
    }
    void heapify_down(int ind)
    {

        int left_child = 2 * ind + 1;
        int right_child = 2 * ind + 2;
        int largest_ind = ind;
        if (left_child < size && arr[largest_ind]->freq > arr[left_child]->freq)
        {
            largest_ind = left_child;
        }
        if (right_child < size && arr[largest_ind]->freq > arr[right_child]->freq)
        {
            largest_ind = right_child;
        }
        if (largest_ind == ind)
        {
            return;
        }
        swap_arr(ind, largest_ind);
        heapify_down(largest_ind);
    }
    void add(node *data)
    {
        if (size == cap)
        {
            return; // the heap is full
        }
        if (size == 0)
        {
            arr[size] = data;
            size++;
            return;
        }
        arr[size] = data;
        heapify_up(size);
        size++;
    }

    node *del()
    {
        // this would delete the minimum one
        if (size == 0)
        {
            return nullptr; // nothing to delete
        }
        if (size == 1)
        {
            size--;
            return arr[0];
        }
        node *tmp = arr[0];
        swap_arr(0, size - 1);
        size--;
        heapify_down(0);
        return tmp;
    }

    bool is_empty()
    {
        if (size == 0)
        {
            return true;
        }
        return false;
    }
};

void get_codes(node * root,string code){
    if(root == nullptr){
        return;
    }
    if(root->left == nullptr && root->right == nullptr){
        cout<<root->data<<" : "<<code<<endl;
    }

    get_codes(root->left,code+"0");
    get_codes(root->right,code+"1");
}

void decode(node * root, string code){
    // i have to decode from the binary data
    node * cur = root;
    for(char bit : code){
        if(bit == '0'){
            cur = cur->left;
        }
        if(bit == '1'){
            cur = cur->right;
        }
        if(cur->left == nullptr && cur->right == nullptr){
            cout<<cur->data<<" ";
            cur = root;
        }
    }
}

int main()
{
    // now i have to be making the huff man through the min heap
    // by the end i will have a single binary tree
    node *n1 = new node('a', 10, nullptr, nullptr);
    node *n2 = new node('f', 5, nullptr, nullptr);
    node *n3 = new node('b', 7, nullptr, nullptr);
    node *n4 = new node('c', 8, nullptr, nullptr);
    node *n5 = new node('d', 13, nullptr, nullptr);
    node *n6 = new node('j', 9, nullptr, nullptr);
    node *n7 = new node('k', 3, nullptr, nullptr);
    node *n8 = new node('e', 6, nullptr, nullptr);
    heap h_min(10);
    h_min.add(n1);
    h_min.add(n2);
    h_min.add(n3);
    h_min.add(n4);
    h_min.add(n5);
    h_min.add(n6);
    h_min.add(n7);
    h_min.add(n8);

    node * root = nullptr; 
    while (!h_min.is_empty())
    {
        node *child1 = h_min.del();
        if(h_min.is_empty()){
            root = child1;
            break;
        }
        node *child2 = h_min.del();
        node * par = new node(' ',child1->freq+child2->freq,child1,child2);
        h_min.add(par);
    }



    get_codes(root, "");
    decode(root,"00111000");
    cout<<endl;
}