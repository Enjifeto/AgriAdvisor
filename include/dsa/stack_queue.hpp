#pragma once

// Array-based stack; when full, the oldest item is dropped
template <class T, int N> class Stack {
    T a[N]; int start = 0, n = 0;
public:
    void push(const T& v) { a[(start + n) % N] = v; if (n < N) n++; else start = (start + 1) % N; }
    bool pop(T& out) { if (!n) return false; out = a[(start + --n) % N]; return true; }
    void clear() { n = 0; }
};

// Linked-list queue
template <class T> class Queue {
    struct Node { T value; Node* next; };
    Node *front = nullptr, *back = nullptr;
public:
    Queue() = default;
    Queue(const Queue&) = delete;
    ~Queue() { T t; while (pop(t)) {} }
    bool empty() const { return !front; }
    void push(const T& v) {
        Node* n = new Node{v, nullptr};
        if (back) back->next = n; else front = n;
        back = n;
    }
    bool pop(T& out) {
        if (!front) return false;
        Node* t = front; out = t->value; front = t->next;
        if (!front) back = nullptr;
        delete t; return true;
    }
};
