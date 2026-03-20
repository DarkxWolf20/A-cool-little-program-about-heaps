#include "Heap.h"
#include <algorithm>
#include <iostream>
using namespace std;


// Default constructor
Heap::Heap() {
    capacity = 10;
    heap = new int[capacity];
    n = -1;
}


// Constructor with capacity
Heap::Heap(int c) {
    capacity = c > 0 ? c : 10;
    heap = new int[capacity];
    n = -1;
}


// Build heap from array (min-heap)
Heap::Heap(int* a, int size) {
    capacity = size > 0 ? size : 10;
    heap = new int[capacity];


    for (int i = 0; i < size; ++i)
        heap[i] = a[i];


    n = size - 1;
    percolate();
}


// Add new key (min-heap percolate up)
void Heap::add(int key) {
    if (n + 1 == capacity)
        doubleCapacity();


    ++n;
    heap[n] = key;


    int i = n;
    while (i > 0 && heap[(i - 1) / 2] > heap[i]) {
        swap(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}


// Remove min element (root)
int Heap::poll() {
    if (n < 0) return -1; // empty


    int top = heap[0];
    heap[0] = heap[n];
    --n;
    if (n >= 0) sink(0);
    return top;
}


// Heap size
int Heap::size() {
    return n + 1;
}


// Copy internal array
int* Heap::toArray() {
    int *arr = new int[n + 1];
    for (int i = 0; i <= n; ++i) arr[i] = heap[i];
    return arr;
}


// Return sorted array copy (ascending)
int* Heap::sortedArray() {
    Heap copy(*this);
    int s = copy.size();
    int *arr = new int[s];
    for (int i = 0; i < s; ++i) {
        arr[i] = copy.poll(); // poll() returns ascending order for min-heap
    }
    return arr;
}


// Sink operation (min-heap)
void Heap::sink(int x) {
    while (2 * x + 1 <= n) {
        int left = 2 * x + 1;
        int right = 2 * x + 2;
        int smallest = left;


        if (right <= n && heap[right] < heap[left])
            smallest = right;


        if (heap[x] <= heap[smallest])
            break;


        swap(heap[x], heap[smallest]);
        x = smallest;
    }
}


// Build heap (heapify)
void Heap::percolate() {
    // start from last parent down to 0
    for (int i = (n - 1) / 2; i >= 0; --i) {
        sink(i);
        if (i == 0) break; // avoid infinite loop when i is unsigned in some contexts
    }
}


// Double capacity
void Heap::doubleCapacity() {
    int newCap = capacity > 0 ? capacity * 2 : 10;
    int *newHeap = new int[newCap];
    for (int i = 0; i <= n; ++i) newHeap[i] = heap[i];
    delete[] heap;
    heap = newHeap;
    capacity = newCap;
}


// Copy constructor (deep copy)
Heap::Heap(const Heap& h) {
    capacity = h.capacity;
    n = h.n;
    heap = new int[capacity];
    for (int i = 0; i <= n; ++i) heap[i] = h.heap[i];
}


// Assignment operator (deep copy)
Heap& Heap::operator=(const Heap& h) {
    if (this != &h) {
        delete[] heap;
        capacity = h.capacity;
        n = h.n;
        heap = new int[capacity];
        for (int i = 0; i <= n; ++i) heap[i] = h.heap[i];
    }
    return *this;
}


// Destructor
Heap::~Heap() {
    delete[] heap;
}

