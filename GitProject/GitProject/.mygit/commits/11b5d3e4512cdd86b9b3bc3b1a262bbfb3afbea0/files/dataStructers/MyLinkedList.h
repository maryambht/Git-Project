#ifndef MY_LINKED_LIST_H
#define MY_LINKED_LIST_H

#include <iostream>
using namespace std;

template <class T>
class LinkedListNode {
public:
    T value;
    LinkedListNode* prev;
    LinkedListNode* next;

    LinkedListNode(T v) {
        value = v;
        prev = NULL;
        next = NULL;
    }
};

template <class T>
class MyLinkedList {
private:
    LinkedListNode<T>* head;
    LinkedListNode<T>* tail;
    int linkedListSize;

public:
    MyLinkedList() {
        head = NULL;
        tail = NULL;
        linkedListSize = 0;
    }

    MyLinkedList(const MyLinkedList& other) {
        head = NULL;
        tail = NULL;
        linkedListSize = 0;
        LinkedListNode<T>* current = other.head;
        while (current != NULL) {
            insert(current->value);
            current = current->next;
        }
    }

    MyLinkedList& operator=(MyLinkedList other) {
        LinkedListNode<T>* tempHead = head;
        head = other.head;
        other.head = tempHead;

        LinkedListNode<T>* tempTail = tail;
        tail = other.tail;
        other.tail = tempTail;

        linkedListSize = other.linkedListSize;
        return *this;
    }

    ~MyLinkedList() {
        clear();
    }

    void insert(T value) {
        LinkedListNode<T>* newNode = new LinkedListNode<T>(value);
        if (head == NULL) {
            head = newNode;
            tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        linkedListSize++;
    }

    void removeLast() {
        if (tail == NULL)
            return;
        LinkedListNode<T>* node = tail;
        tail = tail->prev;
        if (tail == NULL)
            head = NULL;
        else
            tail->next = NULL;
        delete node;
        linkedListSize--;
    }

    LinkedListNode<T>* search(T value) {
        LinkedListNode<T>* current = tail;
        while (current != NULL) {
            if (current->value == value)
                return current;
            current = current->prev;
        }
        return NULL;
    }

    LinkedListNode<T>* getHead() {
        return head;
    }

    LinkedListNode<T>* getTail() {
        return tail;
    }

    void clear() {
        while (head != NULL) {
            LinkedListNode<T>* nextNode = head->next;
            delete head;
            head = nextNode;
        }
        tail = NULL;
        linkedListSize = 0;
    }

    int size() {
        return linkedListSize;
    }

    bool isEmpty() {
        return linkedListSize == 0;
    }
};

#endif