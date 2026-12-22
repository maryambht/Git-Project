#ifndef My_Array_List_H
#define My_Array_List_H

#include <string>
#include "../exception/VcsException.h"

using namespace std;

template <class T>
class MyArrayList {
private:
    T* arr;
    int arraySize;
    int capacity;

    void resize() {
        capacity = capacity * 2;
        T* temp = new T[capacity];
        for (int i = 0; i < arraySize; i++)
            temp[i] = arr[i];
        delete[] arr;
        arr = temp;
    }

    void isValid(int index) {
        if (index < 0 || index >= arraySize)
            throw DataStructureException("index out of range");
    }

    void merge(T* temp, int left, int mid, int right) {
        int i = left, j = mid + 1, k = left;
        while (i <= mid && j <= right) {
            if (arr[j] < arr[i])
                temp[k++] = arr[j++];
            else
                temp[k++] = arr[i++];
        }
        while (i <= mid)
            temp[k++] = arr[i++];
        while (j <= right)
            temp[k++] = arr[j++];
        for (k = left; k <= right; k++)
            arr[k] = temp[k];
    }
    void mergeSort(T* temp, int left, int right) {
        if (left >= right)
            return;
        int mid = (left + right) / 2;
        mergeSort(temp, left, mid);
        mergeSort(temp, mid + 1, right);
        merge(temp, left, mid, right);
    }

public:
    MyArrayList() {
        capacity = 8;
        arraySize = 0;
        arr = new T[capacity];
    }

    MyArrayList(const MyArrayList& other) {
        capacity = other.capacity;
        arraySize = other.arraySize;
        arr = new T[capacity];
        for (int i = 0; i < arraySize; i++)
            arr[i] = other.arr[i];
    }

    MyArrayList& operator=(MyArrayList other) {
        T* temp = arr;
        arr = other.arr;
        other.arr = temp;
        arraySize = other.arraySize;
        capacity = other.capacity;
        return *this;
    }

    ~MyArrayList() {
        delete[] arr;
    }

    void add(T value) {
        if (arraySize == capacity)
            resize();
        arr[arraySize] = value;
        arraySize++;
    }

    T& get(int index) {
        isValid(index);
        return arr[index];
    }

    void set(int index, T value) {
        isValid(index);
        arr[index] = value;
    }

    void remove(int index) {
        isValid(index);
        for (int i = index; i < arraySize - 1; i++)
            arr[i] = arr[i + 1];
        arraySize--;
    }

    void removeLast() {
        remove(arraySize - 1);
    }

    int size() {
        return arraySize;
    }

    bool isEmpty() {
        return arraySize == 0;
    }
    void sort() {
        T* temp = new T[capacity];
        mergeSort(temp, 0, arraySize - 1);
        delete[] temp;
    }
    void clear() {
        arraySize = 0;
    }
};
#endif
