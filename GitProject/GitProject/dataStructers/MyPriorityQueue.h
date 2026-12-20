#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "../exception/VcsException.h"
#include "MyArrayList.h"
using namespace std;

template <class T>
class MyPriorityQueue {
private:
    MyArrayList<T> heap;

    int parent(int index) {
        return (index - 1) / 2;
    }

    int leftChild(int index) {
        return 2 * index + 1;
    }

    int rightChild(int index) {
        return 2 * index + 2;
    }

    void swapNode(int i, int j) {
        T temp = heap.get(i);
        heap.get(i) = heap.get(j);
        heap.get(j) = temp;
    }

    void upheap(int index) {
        while (index > 0 && heap.get(index) > heap.get(parent(index))) {
            swapNode(index, parent(index));
            index = parent(index);
        }
    }

    void downheap(int index) {
        int left = leftChild(index);
        int right = rightChild(index);
        int largest = index;

        if (left < heap.size() && heap.get(left) > heap.get(largest))
            largest = left;
        if (right < heap.size() && heap.get(right) > heap.get(largest))
            largest = right;

        if (largest != index) {
            swapNode(index, largest);
            downheap(largest);
        }
    }

public:
    void insert(T value) {
        heap.add(value);
        upheap(heap.size() - 1);
    }
    T getMax() {
        if (heap.isEmpty())
            throw DataStructureException("priority queue is empty");
        return heap.get(0);
    }

    T removeMax() {
        if (heap.isEmpty())
            throw DataStructureException("priority queue is empty");

        T maxValue = heap.get(0);
        heap.set(0, heap.get(heap.size() - 1));
        heap.removeLast();
        if (!heap.isEmpty())
            downheap(0);

        return maxValue;
    }
    int size() {
        return heap.size();
    }

    bool isEmpty() {
        return heap.isEmpty();
    }
};

#endif