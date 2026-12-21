#include <iostream>
#include <vector>
using namespace std;

// currently i am building for undirected and unweighted graph

// from the adjacency matrix

class graph_arr
{
    int cap; // the cap here tells us the number of vertices
    int **adj;

public:
    graph_arr(int c)
    {
        cap = c;
        adj = new int *[cap]; // it is an array of pointers
        // for initializing the matrix to 0:
        for (int i = 0; i < cap; i++)
        {
            adj[i] = new int[cap];
            for (int j = 0; j < cap; j++)
            {
                adj[i][j] = 0;
            }
        }
    }

    void add_edge(int ver1, int ver2)
    {
        // the edge esteblish a connecion between the two vertices
        if (ver1 < 0 || ver1 >= cap || ver2 < 0 || ver2 >= cap)
        {
            cout << "Out of bound" << endl;
            return;
        }
        adj[ver1][ver2] = 1;
        adj[ver2][ver1] = 1;
    }
    void display()
    {
        // this will display the edges between the vertices:
        for (int i = 0; i < cap; i++)
        {
            for (int j = 0; j < cap; j++)
            {
                if (adj[i][j] == 1)
                {
                    cout << i << "->" << j << endl;
                }
            }
        }
    }
};

struct neighbour
{
    // a simple linked list
    int data;
    neighbour *next;
    neighbour(int d, neighbour *n) : data(d), next(n) {}
};
struct nodes_list
{
    // this is also a simple linked list class
    // the head and the tail in this class is for the other list that is
    // neighbours which this one is using
    int data;
    nodes_list *next;
    neighbour *head;
    neighbour *tail;
    nodes_list(int d, nodes_list *n, neighbour *h, neighbour *t) : data(d),
                                                                   next(n), head(h), tail(t) {}
};

class quee
{
    int front;
    int rear;
    nodes_list **arr;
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
        arr = new nodes_list *[cap];
    }
    void resize()
    {
        if (size != cap)
        {
            return;
        }
        cap = cap * 2;
        nodes_list **data = new nodes_list *[cap];
        for (int i = 0; i < size; i++)
        {
            data[i] = arr[(front + i) % size];
        }
        delete[] arr;
        arr = data;
        front = 0;
        rear = size - 1;
    }

    void enquee(nodes_list *d)
    {
        if (size == cap)
        {
            resize();
        }
        rear = (rear + 1) % cap;
        arr[rear] = d;
        size++;
    }
    nodes_list *dequee()
    {
        if (size == 0)
        {
            return nullptr;
        }
        nodes_list *tmp = arr[front];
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

class graph_list
{
    nodes_list *head;
    nodes_list *tail;

public:
    graph_list()
    {
        head = nullptr;
        tail = nullptr;
    }
    void insert(int data)
    {
        nodes_list *in = new nodes_list(data, nullptr, nullptr, nullptr);
        if (head == nullptr)
        {
            head = tail = in;
            return;
        }
        tail->next = in;
        tail = in;
    }

    bool valid_neighbour(neighbour *tmp_n, int vert)
    {
        while (tmp_n != nullptr)
        {
            if (tmp_n->data == vert)
            {
                return false;
            }
            tmp_n = tmp_n->next;
        }
        return true;
    }

    nodes_list *valid_vert(nodes_list *tmp, int vert)
    {
        while (tmp != nullptr)
        {
            if (tmp->data == vert)
            {
                return tmp;
            }
            tmp = tmp->next;
        }
        return nullptr;
    }

    void add_neighbour(int vert1, int vert2)
    {
        // this function will check for the vetrt if it is present and then add
        // it as the neighbour for the required vertex. both will be neighbours to
        // each other as this is the undircted case
        if (vert1 == vert2)
        {
            return; // no self loop allowed
        }
        nodes_list *tmp = valid_vert(head, vert1);

        nodes_list *tmp2 = valid_vert(head, vert2);

        if (!tmp || !tmp2)
        {
            cout << "Vertex not present!" << endl;
            return;
        }
        else
        {
            // now i have to look if the vert2 is already the neighbour of the
            // the vert1
            neighbour *in = new neighbour(vert2, nullptr);
            neighbour *in_2 = new neighbour(vert1, nullptr);
            if (tmp->head == nullptr)
            {
                tmp->head = tmp->tail = in;
            }

            else
            {
                if (!valid_neighbour(tmp->head, vert2))
                {
                    cout << "Already a neighbour!!" << endl;
                    delete in;
                    delete in_2;
                    return;
                }
                tmp->tail->next = in;
                tmp->tail = in;
            }
            if (tmp2->head == nullptr)
            {
                tmp2->head = tmp2->tail = in_2;
            }
            else
            {
                tmp2->tail->next = in_2;
                tmp2->tail = in_2;
            }
        }
    }

    bool del_one_way(int vert, int neigh)
    {
        nodes_list *tmp = valid_vert(head, vert);
        if (!tmp || valid_neighbour(tmp->head, neigh))
            return false;

        if (tmp->head->next == nullptr)
        {
            neighbour *temp = tmp->head;
            tmp->head = tmp->tail = nullptr;
            delete temp;
            return true;
        }
        if (tmp->head->data == neigh)
        {
            neighbour *temp = tmp->head;
            tmp->head = temp->next;
            delete temp;
            return true;
        }
        neighbour *parent = tmp->head;
        while (parent->next->data != neigh)
            parent = parent->next;

        neighbour *temp = parent->next;
        parent->next = temp->next;
        if (temp == tmp->tail)
            tmp->tail = parent;
        delete temp;
        return true;
    }

    void del_nighbour(int vert, int neigh)
    {
        if (!valid_vert(head, vert) || !valid_vert(head, neigh))
        {
            cout << "Vertex not present!" << endl;
            return;
        }
        if (!del_one_way(vert, neigh))
        {
            cout << "The neighbour does not exist!" << endl;
            return;
        }
        del_one_way(neigh, vert);
    }

    // now i have to be making the bfs
    // the bfs is in level order so i would be using a quee

    nodes_list *search_vertix(int data)
    {
        nodes_list *temp = head;
        while (temp != nullptr)
        {
            if (temp->data == data)
            {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    bool search_visit(vector<int> &visited, int req)
    {
        for (int i = 0; i < visited.size(); i++)
        {
            if (visited[i] == req)
            {
                return true;
            }
        }
        return false;
    }

    // if i want the shortest distance to a vertex from the start then i would
    // have to store the parents. The parent who first discovered the vertex would
    // be stored as the parent to the vertex
    // for this case i would make a parent array where the indexes would be the
    // vertex and the value stored at the index would be the parent of the vertex
    int largest_vertex()
    {
        nodes_list *cur = head;
        int largest = -9999;
        while (cur != nullptr)
        {
            if (cur->data > largest)
            {
                largest = cur->data;
            }
            cur = cur->next;
        }
        return largest;
    }
    void bfs(nodes_list *start)
    {
        if (start == nullptr || search_vertix(start->data) == nullptr)
        {
            return;
        }
        nodes_list *parent[largest_vertex()+1] = {nullptr}; // array of size of the largest integer stored in the graph
        quee q;
        vector<int> visited;
        nodes_list *temp;
        neighbour *temp2;
        visited.push_back(start->data);
        q.enquee(start);

        while (q.empty() != 0)
        {
            temp = q.dequee();
            short_path(parent,temp->data);
            cout<<endl;
            temp2 = temp->head;
            while (temp2 != nullptr)
            {
                nodes_list *convert_node = search_vertix(temp2->data);
                if (!search_visit(visited, temp2->data) && convert_node != nullptr)
                {
                    q.enquee(convert_node);
                    parent[convert_node->data] = temp; // this is done to store the shortest path
                    // i will show the shortest path of each node from the start
                    visited.push_back(temp2->data);
                }
                temp2 = temp2->next;
            }
        }
    }

    void short_path(nodes_list * par[], int req){
        // a helper function for the bfs
        // this will print the shortest path from the req till the start

        if(par[req] == nullptr){
            cout<<req;
            return;
        }
        short_path(par,par[req]->data);
        cout<<"->"<<req;
    }

    void dfs(nodes_list *start, vector<int> & visited)
    {
        if (start == nullptr ||  search_vertix(start->data) == nullptr)
        {
            return;
        }
        // we have to be using stack for the dfs and that is why we can simply
        // use recusion instead
        // this is used for the backtracking
        visited.push_back(start->data);
        cout<<start->data<<" ";
        neighbour * cur = start->head;
        while(cur!=nullptr){
            if(!search_visit(visited,cur->data)){
                // not visited
                dfs(search_vertix(cur->data),visited);
            };
            cur = cur->next;
        }
    }
};

int main()
{
    // ================= adjacency list =================
    graph_list g;

    // vertices 1..5 form one component, 7 and 8 form a separate one
    for (int i = 1; i <= 5; i++)
        g.insert(i);
    g.insert(7);
    g.insert(8);

    // edges: 1-2, 1-3, 2-4, 3-4, 4-5 and 7-8
    g.add_neighbour(1, 2);
    g.add_neighbour(1, 3);
    g.add_neighbour(2, 4);
    g.add_neighbour(3, 4);
    g.add_neighbour(4, 5);
    g.add_neighbour(7, 8);

    cout << "=== error cases ===" << endl;
    g.add_neighbour(1, 2);  // duplicate edge -> "Already a neighbour!!"
    g.add_neighbour(1, 99); // missing vertex -> "Vertex not present!"
    g.add_neighbour(3, 3);  // self loop -> silently ignored

    cout << "\n=== BFS from 1 (shortest path to each vertex) ===" << endl;
    g.bfs(g.search_vertix(1));

    cout << "\n=== DFS from 1 ===" << endl;
    vector<int> visited1;
    g.dfs(g.search_vertix(1), visited1);
    cout << endl;

    cout << "\n=== DFS from 7 (separate component) ===" << endl;
    vector<int> visited7;
    g.dfs(g.search_vertix(7), visited7);
    cout << endl;

    cout << "\n=== BFS and DFS from a missing vertex (should print nothing) ===" << endl;
    g.bfs(g.search_vertix(99));
    vector<int> visited99;
    g.dfs(g.search_vertix(99), visited99);

    cout << "\n=== delete edge 1-2 ===" << endl;
    g.del_nighbour(1, 2);
    g.del_nighbour(1, 2);  // already gone -> "The neighbour does not exist!"
    g.del_nighbour(1, 99); // missing vertex -> "Vertex not present!"

    cout << "\n=== BFS from 1 after deleting 1-2 ===" << endl;
    g.bfs(g.search_vertix(1));

    cout << "\n=== DFS from 1 after deleting 1-2 ===" << endl;
    vector<int> visited_after;
    g.dfs(g.search_vertix(1), visited_after);
    cout << endl;

    // ================= adjacency matrix =================
    cout << "\n=== adjacency matrix (5 vertices, 0..4) ===" << endl;
    graph_arr m(5);
    m.add_edge(0, 1);
    m.add_edge(0, 2);
    m.add_edge(1, 3);
    m.add_edge(3, 4);
    m.add_edge(0, 9); // out of range -> "Out of bound"
    m.display();

    return 0;
}