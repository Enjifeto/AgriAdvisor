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
    ArrayList(ArrayList&& o) noexcept : a(o.a), n(o.n), cap(o.cap) { o.a = nullptr; o.n = 0; o.cap = 0; }
    ~ArrayList() { delete[] a; }
    ArrayList& operator=(const ArrayList& o) {
        if (this != &o) {
            if (o.n > cap) {
                int next = o.n < 8 ? 8 : o.n;
                T* b = new T[next];
                delete[] a; a = b; cap = next;
            }
            n = o.n;
            for (int i = 0; i < n; i++) a[i] = o.a[i];
        }
        return *this;
    }
    ArrayList& operator=(ArrayList&& o) noexcept {
        if (this != &o) {
            delete[] a;
            a = o.a; n = o.n; cap = o.cap;
            o.a = nullptr; o.n = 0; o.cap = 0;
        }
        return *this;
    }
    void reserve(int minCap) {
        if (minCap <= cap) return;
        int next = cap ? cap : 8;
        while (next < minCap) next *= 2;
        T* b = new T[next];
        for (int i = 0; i < n; i++) b[i] = static_cast<T&&>(a[i]);
        delete[] a; a = b; cap = next;
    }
    void push(const T& v) {
        if (n == cap) {
            T copy = v;
            reserve(cap ? cap * 2 : 8);
            a[n++] = static_cast<T&&>(copy);
            return;
        }
        a[n++] = v;
    }
    void removeAt(int i) { if (i < 0 || i >= n) return; for (; i + 1 < n; i++) a[i] = static_cast<T&&>(a[i + 1]); n--; }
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
