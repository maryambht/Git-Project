#ifndef MY_HASH_MAP_H
#define MY_HASH_MAP_H

#include <string>
#include "MyArrayList.h"

using namespace std;

template <class T>

class HashNode {
public:
    string key;
    T value;
    HashNode* next;

    HashNode(string k, T v) {
        key = k;
        value = v;
        next = NULL;
    }
};

template <class T>
class MyHashMap {
private:
    HashNode<T>** table;
    int hashMapSize;
    int capacity;

    int hashFunction(string key, int tableSize) {
        unsigned long long hash = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hash = hash * 31 + (unsigned char)key[i];
        return hash % tableSize;
    }

    HashNode<T>** createTable(int tableSize) {
        HashNode<T>** newTable = new HashNode<T>*[tableSize];
        for (int i = 0; i < tableSize; i++)
            newTable[i] = NULL;
        return newTable;
    }
    void resize() {
        int newCapacity = capacity * 2;
        HashNode<T>** newTable = createTable(newCapacity);
        for (int i = 0; i < capacity; i++) {
            HashNode<T>* current = table[i];
            while (current != NULL) {
                HashNode<T>* nextNode = current->next;
                int index = hashFunction(current->key, newCapacity);
                current->next = newTable[index];
                newTable[index] = current;
                current = nextNode;
            }
        }
        delete[] table;
        table = newTable;
        capacity = newCapacity;
    }

public:
    MyHashMap() {
        capacity = 16;
        hashMapSize = 0;
        table = createTable(capacity);
    }

    MyHashMap(const MyHashMap& other) {
        capacity = other.capacity;
        hashMapSize = 0;
        table = createTable(capacity);
        for (int i = 0; i < other.capacity; i++) {
            HashNode<T>* current = other.table[i];
            while (current != NULL) {
                insert(current->key, current->value);
                current = current->next;
            }
        }
    }

    MyHashMap& operator=(MyHashMap other) {
        HashNode<T>** tempTable = table;
        table = other.table;
        other.table = tempTable;

        int tempCapacity = capacity;
        capacity = other.capacity;
        other.capacity = tempCapacity;

        hashMapSize = other.hashMapSize;
        return *this;
    }

    ~MyHashMap() {
        clear();
        delete[] table;
    }
    void insert(string key, T value) {
        T* found = search(key);
        if (found != NULL) {
            *found = value;
            return;
        }
        if ((hashMapSize + 1) * 4 > capacity * 3)
            resize();
        int index = hashFunction(key, capacity);
        HashNode<T>* newNode = new HashNode<T>(key, value);
        newNode->next = table[index];
        table[index] = newNode;
        hashMapSize++;
    }

    T* search(string key) {
        HashNode<T>* current = table[hashFunction(key, capacity)];
        while (current != NULL) {
            if (current->key == key)
                return &current->value;
            current = current->next;
        }
        return NULL;
    }

    bool remove(string key) {
        int index = hashFunction(key, capacity);
        HashNode<T>* current = table[index];
        HashNode<T>* previous = NULL;
        while (current != NULL) {
            if (current->key == key) {
                if (previous == NULL)
                    table[index] = current->next;
                else
                    previous->next = current->next;
                delete current;
                hashMapSize--;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void getKeys(MyArrayList<string>& keys) {
        for (int i = 0; i < capacity; i++) {
            HashNode<T>* current = table[i];
            while (current != NULL) {
                keys.add(current->key);
                current = current->next;
            }
        }
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            while (table[i] != NULL) {
                HashNode<T>* nextNode = table[i]->next;
                delete table[i];
                table[i] = nextNode;
            }
        }
        hashMapSize = 0;
    }

    int size() {
        return hashMapSize;
    }

    bool isEmpty() {
        return hashMapSize == 0;
    }
};

#endif