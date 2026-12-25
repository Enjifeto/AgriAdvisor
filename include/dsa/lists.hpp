#pragma once

// Fixed-size (static) array list
template <class T, int N> class StaticList {
    T a[N]; int n = 0;
public:
    bool push(const T& v) { if (n == N) return false; a[n++] = v; return true; }
    int size() const { return n; }
    T& operator[](int i) { return a[i]; }
};

// Growable array list
template <class T> class ArrayList {
    T* a = nullptr; int n = 0, cap = 0;
public:
    ArrayList() = default;
    ArrayList(const ArrayList& o) { *this = o; }
    ~ArrayList() { delete[] a; }
    ArrayList& operator=(const ArrayList& o) {
        if (this != &o) { n = 0; for (int i = 0; i < o.n; i++) push(o.a[i]); }
        return *this;
    }
    void push(const T& v) {
        T copy = v;
        if (n == cap) {
            cap = cap ? cap * 2 : 8;
            T* b = new T[cap];
            for (int i = 0; i < n; i++) b[i] = a[i];
            delete[] a; a = b;
        }
        a[n++] = copy;
    }
    void removeAt(int i) { for (; i + 1 < n; i++) a[i] = a[i + 1]; n--; }
    int size() const { return n; }
    T& operator[](int i) { return a[i]; }
    const T& operator[](int i) const { return a[i]; }
    T* data() { return a; }
    const T* data() const { return a; }
};

template <class T> class LinkedList {
public:
    struct Node { T value; Node* next; };
    Node* head = nullptr;
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    ~LinkedList() { while (head) { Node* t = head; head = head->next; delete t; } }
    void pushFront(const T& v) { head = new Node{v, head}; }
    bool contains(const T& v) const {
        for (Node* p = head; p; p = p->next) if (p->value == v) return true;
        return false;
    }
    bool remove(const T& v) {
        for (Node** p = &head; *p; p = &(*p)->next)
            if ((*p)->value == v) { Node* t = *p; *p = t->next; delete t; return true; }
        return false;
    }
};
