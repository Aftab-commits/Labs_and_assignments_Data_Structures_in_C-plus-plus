// now i have to be making a graph using the adjacency matrix and the vextrs of the list
#include <iostream>
#include <vector>

using namespace std;

class quee
{
    int cap;
    int *arr;
    int size;
    int front = 0;
    int rear = -1;

public:
    quee()
    {
        cap = 20;
        arr = new int[cap];
        size = 0;
        rear = -1;
        front = 0;
    }

    void resize()
    {
        if (size != cap)
        {
            return;
        }
        cap = 2 * cap;
        int *new_arr = new int[cap];
        for (int i = 0; i < size; i++)
        {
            new_arr[i] = arr[(front + i) % size];
        }
        delete arr;
        arr = new_arr;
        front = 0;
        rear = size - 1;
    }

    void enquee(int data)
    {
        if (size == cap)
        {
            resize();
        }
        rear = (rear + 1) % cap;
        arr[rear] = data;
        size++;
    }
    int dequee()
    {
        if (size == 0)
        {
            return -99;
        }
        int tmp = arr[front];
        front = (front + 1) % cap;
        size--;
        return tmp;
    }
    bool empty()
    {
        if (size == 0)
        {
            return true;
        }
        return false;
    }
};

class arr_graph
{
    int **arr;
    int cap;

    arr_graph(int c)
    {
        cap = c;
        *arr = new int[cap]; // a two d has been made
        // i have to initilize the matrix to 0
        for (int i = 0; i < cap; i++)
        {
            for (int j = 0; j < cap; j++)
            {
                arr[i][j] = 0;
            }
        }
    }

    bool valid(int a)
    {
        for (int i = 0; i < cap; i++)
        {
            if (arr[0][i] == a)
            {
                return true;
            }
        }
        return false;
    }
    void insert(int a, int b)
    {
        // i have to mark an edge between the a and b
        // i am considering an undirected one
        if (valid(a) == false || valid(b) == false)
        {
            cout << "The vertex does not exist!";
            return;
        }
        arr[a][b] = 1;
        arr[b][a] = 1;
    }

    void del_edge(int a, int b)
    {
        if (valid(a) == false || valid(b) == false)
        {
            cout << "The vertex does not exist!";
            return;
        }
        if (arr[a][b] == 0)
        {
            cout << "Already no edge!";
            return;
        }
        arr[a][b] = 0;
        arr[b][a] = 0;
    }

    bool visited(int data, vector<int> &visit)
    {
        for (int i = 0; i < visit.size(); i++)
        {
            if (visit[i] == data)
            {
                return true;
            }
        }
        return false;
    }
    void bfs(int start)
    {
        // it has to be done through the quee
        if (valid(start) == false)
        {
            return;
        }
        vector<int> visit;
        quee q;
        q.enquee(start);
        visit.push_back(start);
        while (q.empty() == false)
        {
            start = q.dequee();
            cout << start << " " << endl;

            for (int i = 0; i < cap; i++)
            {
                if (arr[start][i] == 1 && visited(i, visit) == false)
                {
                    q.enquee(i);
                    visit.push_back(i);
                    visit.push_back(i);
                }
            }
        }
    }

    void dfs_helper(int start, vector<int> &visit_d)
    {
        cout << start << " ";
        visit_d.push_back(start);
        for (int i = 0; i < cap; i++)
        {
            if (arr[start][i] == 1 && visited(i, visit_d) == false)
            {
                dfs_helper(i, visit_d);
            }
        }
        return;
    }

    void dfs()
    {
        vector<int> visit_d;
        dfs_helper(0, visit_d);
    }
};

struct node
{
    int data;
    node *next;
    node(int d, node *n)
    {
        data = d;
        next = n;
    }
};

struct vertex
{
    int data;
    node *head;
    node *tail;
    vertex *next;
    vertex(int d, node *h, node *t, vertex *n)
    {
        data = d;
        head = h;
        tail = t;
        next = n;
    }
};

class quee_list
{
    int front;
    int rear;
    vertex **arr;
    int cap;
    int size;

    // i will be making a circular quee with a array that is resizeable

public:
    quee_list()
    {
        front = 0;
        rear = -1;
        cap = 10;
        size = 0;
        arr = new vertex *[cap];
    }
    void resize()
    {
        if (size != cap)
        {
            return;
        }
        cap = cap * 2;
        vertex **data = new vertex *[cap];
        for (int i = 0; i < size; i++)
        {
            data[i] = arr[(front + i) % size];
        }
        delete[] arr;
        arr = data;
        front = 0;
        rear = size - 1;
    }

    void enquee(vertex *d)
    {
        if (size == cap)
        {
            resize();
        }
        rear = (rear + 1) % cap;
        arr[rear] = d;
        size++;
    }
    vertex *dequee()
    {
        if (size == 0)
        {
            return nullptr;
        }
        vertex *tmp = arr[front];
        front = (front + 1) % cap;
        size--;
        return tmp;
    }

    int empty()
    {
        if (size == 0)
        {
            return 1;
        }
        return 0;
    }
};

class list_graph
{
    vertex *head;
    vertex *tail;

    list_graph()
    {
        head = nullptr;
        tail = nullptr;
    }
    void insert(int data)
    {
        vertex *v = new vertex(data, nullptr, nullptr, nullptr);
        if (head == nullptr)
        {
            head = tail = v;
            return;
        }
        tail->next = v;
        tail = v;
    }

    vertex *find_vertex(int data)
    {
        vertex *cur = head;
        while (cur != nullptr)
        {
            if (cur->data == data)
            {
                return cur;
            }
            cur = cur->next;
        }
        return nullptr;
    }
    void insert_neigh(int data1, int data)
    {
        vertex *vert = find_vertex(data1);
        vertex *neigh = find_vertex(data);
        if (vert == nullptr || neigh == nullptr)
        {
            return;
        }
        node *new_neigh = new node(neigh->data, nullptr);
        if (vert->head == nullptr)
        {
            vert->head = vert->tail = new_neigh;
            insert_neigh(data, data1);
            return;
        }
        vert->tail->next = new_neigh;
        vert->tail = new_neigh;

        insert_neigh(data, data1);
    }

    node *find_par(node *cur, int data)
    {
        while (cur->next != nullptr)
        {
            if (cur->next->data == data)
            {
                return cur;
            }
            cur = cur->next;
        }
        return nullptr;
    }

    void del(int data1, int data)
    {
        vertex *vert = find_vertex(data1);
        vertex *neigh = find_vertex(data);
        if (vert == nullptr || neigh == nullptr)
        {
            return;
        }
        if (vert->head == nullptr)
        {
            return;
        }

        if (vert->head->data == data)
        {
            node *tmp = vert->head;
            vert->head = vert->head->next;
            if (vert->head == vert->tail)
            {
                tail = head;
            }
            delete tmp;
            del(data, data1);
            return;
        }

        node *par_neigh = find_par(vert->head, data);
        if (par_neigh == nullptr)
        {
            return;
        }
        par_neigh->next = par_neigh->next->next;
        if (par_neigh->next == nullptr)
            vert->tail = par_neigh;
        del(data, data1);
    }
    bool visit(vector<int> &visisted, int data)
    {
        for (int i = 0; i < visisted.size(); i++)
        {
            if (visisted[i] == data)
            {
                return true;
            }
        }
        return false;
    }
    void bfs(int start)
    {
        vector<int> visited;
        quee_list q;
        vertex *vert = find_vertex(start);
        if (vert == nullptr)
        {
            return;
        }
        q.enquee(vert);
        visited.push_back(vert->data);
        while (q.empty() != 1)
        {
            vertex *tmp = q.dequee();
            cout << tmp->data << " " << endl;
            node *temp = tmp->head;
            while (temp != nullptr)
            {
                vertex *req = find_vertex(temp->data);
                if (req!= nullptr && visit(visited, req->data) == false)
                {
                    q.enquee(req);
                    visited.push_back(req->data);
                }
                temp = temp->next;
            }
        }
    }

    void dfs(vector<int> & visited, vertex * start){

        cout<<start->data<< " ";
        visited.push_back(start->data);
        node * tmp = start->head;
        while(tmp != nullptr){
            vertex *req = find_vertex(tmp->data);
            if(req!=nullptr && visit(visited,tmp->data) == false){
                dfs(visited, req);
            }
            tmp = tmp->next;
        }
    }
};