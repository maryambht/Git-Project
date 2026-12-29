#ifndef MY_STACK_H
#define MY_STACK_H
#include "MyArrayList.h"
using namespace std;
template <class T>
class MyStack {
private:
    MyArrayList<T> items;
public:
    void push(const T& v) { items.add(v); }
    T pop() { T v = items.get(items.size() - 1); items.removeLast(); return v; }
    T& top() { return items.get(items.size() - 1); }
    bool isEmpty() { return items.isEmpty(); }
    int size() { return items.size(); }
    void clear() { items.clear(); }
   
    void copyAll(MyArrayList<T>& result) { result.clear(); for (int i = 0; i < items.size(); i++) result.add(items.get(i)); }
};
#endif
