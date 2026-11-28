#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct record
{
    int id;
    string source_port;
    string dest_port;
    string air_name;
    int dept_time;
    int arrival_time; // this will be calculated later on the
    int duration;
    int price;
    string status;
    record *left;
    record *right;

    // constructor
    record(int i_d, string sp, string dp, string an, int dt,
           int dur, int pr, string st, record *l, record *r) : id(i_d), source_port(sp),
                                                               dest_port(dp), air_name(an), dept_time(dt), duration(dur),
                                                               price(pr), status(st), left(l), right(r)
    {
        EAT();
    }

    void EAT()
    {
        arrival_time = (duration + dept_time) % 1440;
    }
};

// make the insertion function for the bst
record *insert(record *root, record *flight)
{
    if (root == nullptr)
    {
        return flight;
    }
    if (flight->id > root->id)
    {
        root->right = insert(root->right, flight);
    }
    if (flight->id < root->id)
    {
        root->left = insert(root->left, flight);
    }
    return root; // this will take care of the duplicates
}

void inorder(record *cur)
{
    // this will display the flight records in the ascending order according to
    // the ids
    if (cur == nullptr)
    {
        return;
    }

    inorder(cur->left);

    cout << cur->id << ", " << cur->source_port << ", " << cur->dest_port << ", " << cur->air_name
         << ", " << cur->dept_time << ", " << cur->arrival_time << ", " << cur->duration << ", "
         << cur->price << ", " << cur->status << endl;

    inorder(cur->right);
}

record *search(record *cur, int id)
{
    // this will search for the matching flight thorugh the id
    if (cur == nullptr)
    {
        return nullptr;
    }
    if (id > cur->id)
    {
        return search(cur->right, id);
    }
    else if (id < cur->id)
    {
        return search(cur->left, id);
    }
    else
        return cur; // in case of equal
}

record *search_parent(record *cur, record *req)
{
    // this will give the parent of the matching node
    if (cur == nullptr)
    {
        return nullptr; // if no match found
    }
    if (cur->left == req || cur->right == req)
    {
        return cur;
    }
    if (req->id > cur->id)
    {
        return search_parent(cur->right, req);
    }
    if (req->id < cur->id)
    {
        return search_parent(cur->left, req);
    }
    return nullptr; // in case if the matching node is the root
}

void rem_flight(record *&root, int id)
{
    // this will remove a flight using the id
    record *req = search(root, id); // the record to delete
    if (req == nullptr)
    {
        return;
    }
    record *prnt = search_parent(root, req); // the parent record
    record *tmp;

    if (req->left == nullptr && req->right == nullptr)
    {
        if (prnt != nullptr)
        {
            if (prnt->left == req)
                prnt->left = nullptr;
            if (prnt->right == req)
                prnt->right = nullptr;
        }
        else
        {
            root = nullptr;
        }
        delete req;
        return;
    }

    if (req->left != nullptr && req->right == nullptr)
    {
        if (prnt != nullptr)
        {
            if (prnt->left == req)
                prnt->left = req->left;
            if (prnt->right == req)
                prnt->right = req->left;
        }
        else
        {
            root = req->left;
        }
        delete req;
        return;
    }

    if (req->left == nullptr && req->right != nullptr)
    {
        if (prnt != nullptr)
        {
            if (prnt->left == req)
                prnt->left = req->right;
            if (prnt->right == req)
                prnt->right = req->right;
        }
        else
        {
            // this means that the parent is null and it is only true if deleting the root
            root = req->right;
        }
        delete req;
        return;
    }

    if (req->left != nullptr && req->right != nullptr)
    {
        tmp = req->right;
        while (tmp->left != nullptr)
        {
            tmp = tmp->left;
        }
        req->id = tmp->id;
        req->air_name = tmp->air_name;
        req->arrival_time = tmp->arrival_time;
        req->dept_time = tmp->dept_time;
        req->dest_port = tmp->dest_port;
        req->duration = tmp->duration;
        req->price = tmp->price;
        req->source_port = tmp->source_port;
        req->status = tmp->status;

        // now i can safely delete the tmp
        rem_flight(req->right, tmp->id);
    }
}

string convert_time(int time)
{
    int hour;
    int min;
    string total = "";
    hour = time / 60;
    min = time % 60;
    if (hour < 10)
    {
        total += "0";
    }
    total += to_string(hour);
    total += ":";
    if (min < 10)
    {
        total += "0";
    }
    total += to_string(min);
    return total;
}

// display the time of interval
void display_at(record *cur)
{
    if (cur == nullptr)
    {
        return;
    }

    display_at(cur->left);
    cout << cur->id << "   " << convert_time(cur->arrival_time) << endl;
    display_at(cur->right);
}

// i will be using a text file to save the data and then reading
void save_records(record *cur, ofstream &file)
{
    if (cur == nullptr)
    {
        return;
    }
    file << cur->id << ",";
    file << cur->source_port << ",";
    file << cur->dest_port << ",";
    file << cur->air_name << ",";
    file << cur->dept_time << ",";
    file << cur->duration << ",";
    file << cur->price << ",";
    file << cur->status;
    file << "\n";
    save_records(cur->left, file);
    save_records(cur->right, file);
}

void save(record *root)
{
    ofstream file("flight_records.txt");

    if (!file)
    {
        cout << "File could not be opened!!" << endl;
        return;
    }
    else
    {
        save_records(root, file);
        file.close();
        cout << "Saved Records Successfully!!" << endl;
    }
}

bool read_file(record *&root)
{
    ifstream file("flight_records.txt");
    if (!file)
    {
        cout << "The file cannot be opened!" << endl;
        return false;
    }
    int id, dept_time, duration, price;
    string source_port, dest_port, air_name, status;
    while (file >> id)
    {
        file.ignore();
        getline(file, source_port, ',');

        getline(file, dest_port, ',');

        getline(file, air_name, ',');

        file >> dept_time;

        file.ignore();
        file >> duration;

        file.ignore();
        file >> price;

        file.ignore();
        getline(file, status);
        record *flight = new record(id, source_port, dest_port, air_name, dept_time,
                                    duration, price, status, nullptr, nullptr);
        root = insert(root, flight);
    }
    file.close();
    cout << "The file loaded successfully!" << endl;
    return true;
}

void search_by_route(record *cur, string source, string dest, record *&res)
{
    if (cur == nullptr || res != nullptr)
    {
        return;
    }
    if (cur->source_port == source && cur->dest_port == dest)
    {
        res = cur;
        return;
    }
    search_by_route(cur->left, source, dest, res);
    search_by_route(cur->right, source, dest, res);
}

void display_flight(record *flight)
{
    cout << flight->id << ", " << flight->source_port << ", " << flight->dest_port << ", " << flight->air_name << ", " << flight->dept_time << ", " << flight->duration << ", " << flight->price << ", " << flight->status << endl;
}

int main()
{
    int choice;
    record *root = nullptr;
    while (true)
    {
        cout << "===== File Management System =====" << endl;
        cout << "1. Add a new flight." << endl;
        cout << "2. Search a flight by Id." << endl;
        cout << "3. Delete by flight Id." << endl;
        cout << "4. Display all flights in (ascending flight id)." << endl;
        cout << "5. Calculate flight duration and ETA." << endl;
        cout << "6. Surprise feature." << endl;
        cout << "7. Save flights to file." << endl;
        cout << "8. Load flights from the file." << endl;
        cout << "0. Exit" << endl;
        cout << "===================================== Enter" << endl;
        cout << "Your choice: " << endl;
        cin >> choice;
        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            int id;
            string source_port;
            string dest_port;
            string air_name;
            int dept_time;
            int duration;
            int price;
            string status;
            cout << "==Add info about the flight==" << endl;
            cout << "Enter the flight Id: " << endl;
            cin >> id;
            cin.ignore();
            cout << "Enter the source port of the flight: " << endl;
            getline(cin, source_port);
            cout << "Enter the destination port of the flight: " << endl;
            getline(cin, dest_port);
            cout << "Entet the name of the airline: " << endl;
            getline(cin, air_name);
            cout << "Enter the departure time only in minutes: " << endl;
            cin >> dept_time;
            cout << "Enter the duration of the flight only in minutes: " << endl;
            cin >> duration;
            cout << "Enter the price of the flight: " << endl;
            cin >> price;
            cout << "Enter the status of the flight: " << endl;
            cin >> status;

            if (search(root, id) != nullptr)
            {
                cout << "This flight already exists!";
            }
            else
            {
                record *flight = new record(id, source_port, dest_port, air_name, dept_time,
                                            duration, price, status, nullptr, nullptr);
                root = insert(root, flight);
            }
        }
        else if (choice == 2)
        {
            int id;
            cout << "Enter the id of the flight you want to search for: " << endl;
            cin >> id;

            record *match = search(root, id);

            if (match != nullptr)
                display_flight(match);
            else
            {
                cout << "The flight was not found!!";
            }
        }
        else if (choice == 3)
        {
            int id;
            cout << "Enter the id of the flight you want to delete: " << endl;
            cin >> id;

            if (search(root, id) == nullptr)
            {
                cout << "No flight with this id!" << endl;
            }
            else
            {
                rem_flight(root, id);
                cout << "Deleted!!";
            }
        }
        else if (choice == 4)
        {
            inorder(root);
        }
        else if (choice == 5)
        {
            int id;
            cout << "Enter the flight id: " << endl;
            cin >> id;
            record *req = search(root, id);
            if (req != nullptr)
                cout << "The duration of this flight is: " << req->duration << " minutes and the " << "exprected arrival time is: " << convert_time(req->arrival_time);
            else
            {
                cout << "The flight was not found!";
            }
        }
        else if (choice == 6)
        {
            record *res = nullptr;
            string source;
            string port;
            cout << "Enter the source : " << endl;
            cin.ignore();
            getline(cin, source);
            cout << "Enter the port: " << endl;
            getline(cin, port);
            search_by_route(root, source, port, res);

            if (res != nullptr)
            {
                cout << "The resulting flight is: " << endl;
                display_flight(res);
            }
            else
            {
                cout << "No such flight found!!" << endl;
            }
        }

        else if (choice == 7)
        {
            save(root);
        }
        else if (choice == 8)
        {
            read_file(root); // non duplicate entries from the file will be added
            // to the bst according to the rules
        }
        else
        {
            cout << "Select a valid choice!!";
        }
        cout << endl
             << endl;
    }
}