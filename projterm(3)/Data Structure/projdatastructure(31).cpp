// Sakhtar MaxHeap
#include <iostream>
using namespace std;

const int maxsize = 100;
int heap[maxsize];
int heapsize = 0;

void push(int value)
{
    if (heapsize >= maxsize)
    {
        cout << "Heap is FULL\n";
        return;
    }
    heap[heapsize] = value;
    int index = heapsize;
    heapsize++;
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (heap[index] <= heap[parent])
            break;

        int temp = heap[index];
        heap[index] = heap[parent];
        heap[parent] = temp;
        index = parent;
    }
}

int peek()
{
    if (heapsize == 0)
    {
        cout << "Heap is empty\n";
        return -1;
    }

    return heap[0];
}

int pop()
{
    if (heapsize == 0)
    {
        cout << "Heap is empty\n";
        return -1;
    }

    int top = heap[0];
    heapsize--;

    if (heapsize > 0)
    {
        heap[0] = heap[heapsize];

        int index = 0;

        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < heapsize && heap[left] > heap[largest])
                largest = left;

            if (right < heapsize && heap[right] > heap[largest])
                largest = right;

            if (largest == index)
                break;

            int temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            index = largest;
        }
    }

    return top;
}

int main()
{
    push(1);
    push(322);
    push(67);
    push(100);
    cout << peek() << endl;
    cout << pop() << endl;
    cout << peek() << endl;
    cout << pop() << endl;
    cout << peek() << endl;

    return 0;
}
