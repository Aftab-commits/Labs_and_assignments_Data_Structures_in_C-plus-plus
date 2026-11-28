# Flight Management System using BST

**Course:** Data Structures | **Language:** C++ | **Module:** Binary Search Tree
**Author:** Aftab (FA25-BCS-000), COMSATS University Islamabad, Lahore Campus

## Description

A console program that manages flight records in a Binary Search Tree (BST) ordered by
Flight ID. Flight IDs are unique: a duplicate ID is rejected and no second node is created.
Records can be saved to and loaded from `flights.txt`.

## Features

1. **Add a flight:** inserts a record by Flight ID (duplicates rejected with a message).
2. **Search by Flight ID:** shows the record, or a clear message if the ID doesn't exist.
3. **Delete by Flight ID:** handles a leaf, a node with one child, and a node with two children.
4. **Display all flights:** inorder traversal, so IDs appear in ascending order.
5. **Flight duration and ETA:** `ETA = departure time + duration` (wraps past midnight).
   Each flight is marked **On-Time**, **Early** or **Delayed** by comparing the ETA with the
   scheduled arrival time.
6. **Surprise feature, search by route:** finds a flight by source and destination airport.
7. **Save flights to file:** writes all records to `flights.txt`.
8. **Load flights from file:** reads records from `flights.txt` (also done automatically at startup).

## How to Compile and Run

```
g++ FA25-BCS-000.cpp -o flights
./flights          (Windows: flights.exe)
```

Keep `flights.txt` in the same folder as the program.

## Menu

```
===== File Management System =====
1. Add a new flight.
2. Search a flight by Id.
3. Delete by flight Id.
4. Display all flights in (ascending flight id).
5. Calculate flight duration and ETA.
6. Surprise feature.
7. Save flights to file.
8. Load flights from the file.
0. Exit
```

## Input Formats

| Field | Format | Example |
|---|---|---|
| Flight ID | integer, unique | `101` |
| Source / Destination | text | `Lahore` / `Karachi` |
| Airline | text | `PIA` |
| Departure time | `HH:MM` (24-hour) | `09:30` |
| Scheduled arrival | `HH:MM` (24-hour) | `11:15` |
| Duration | `H:MM` | `1:45` |
| Price | integer (PKR) | `18000` |
| Status | one word | `Scheduled` |

## File Format (`flights.txt`)

One flight per line, comma separated:

```
101,Lahore,Karachi,PIA,09:30,11:15,1:45/1.75,18000,Scheduled
```

Order: ID, source, destination, airline, departure, arrival, duration (`H:MM/decimal hours`),
price, status. Do not use commas inside any field.

## How It Works

- **BST rule:** smaller IDs go to the left subtree, larger IDs to the right.
- **Times** are stored internally as minutes since midnight, so adding a duration is a single
  addition. `convert_time()` turns minutes back into `HH:MM` for display.
- **ETA mark:** ETA equal to scheduled arrival gives On-Time, earlier gives Early, later gives Delayed.
- **Deletion:** a leaf is removed directly, a node with one child is replaced by that child, and a
  node with two children takes the data of its inorder successor (the smallest node in the right
  subtree), which is then removed.
- **Saving** writes the tree in preorder, so the same tree shape is rebuilt when it is loaded.
- **Loading** skips any ID that already exists, so loading twice never creates duplicates.

## Test Cases Checked

- Inserted five or more flights with unique IDs.
- Searched for an existing and a non-existing ID.
- Deleted a leaf node, a node with one child, and a node with two children.
- Displayed all flights and verified ascending ID order.
- Saved, closed and restarted the program, and confirmed the records loaded from `flights.txt`.
- Tried a duplicate Flight ID and confirmed it was rejected.

## Project Files

```
flight-management-system-bst/
├── FA25-BCS-000.docx    (title page, problem statement, code, sample output)
├── FA25-BCS-000.cpp
├── flights.txt          (sample test records)
└── README.md
```
