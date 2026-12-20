#include <iostream>
using namespace std;
class heap1
{
    int arr[50];
    int size;
    int cap;

public:
    heap1(int d, heap1 *l, heap1 *r)
    {
        cap = 50;
        size = 0;
    }

    void swap(int parent, int i)
    {
        int tmp = arr[parent];
        arr[parent] = arr[i];
        arr[i] = tmp;
    }
    void insert(int data)
    {
        // the tree is a complete tree and now this will just
        // insert in the next position
        if (size >= cap)
        {
            return;
        }
        else if (size == 0)
        {
            arr[size] = data;
            size++;
        }
        else
        {
            // i am making the check for the max heap
            arr[size] = data;
            int i = size;
            int parent = (size - 1) / 2;
            // upwards heapify
            while (i > 0)
            {
                if (arr[parent] < arr[i])
                {
                    swap(parent, i);
                }
                i = parent;
                parent = (i - 1) / 2;
            }
            size++;
        }
    }
    void heapify_down(int i)
    {

        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int large = i;

        if (left<size && arr[large] < arr[left])
        {
            large = left;
        }
        if (right < size && arr[large] < arr[right])
        {
            large = right;
        }

        if (large != i)
        {
            swap(i, large);
            heapify_down(large);
        }
    }
    int del()
    {
        // i would always be deleting only the root
        if (size == -1)
        {
            cout << "The heap is empty!!";
            return -99;
        }
        int dele = arr[0];
        arr[0] = arr[size - 1];
        size--;

        // the root has been swaped with the last element
        // i need to check from the top for the heapify

        if (size >= 0)
            heapify_down(0);
        return dele;
    }
};

int main()
{
}