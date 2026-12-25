#pragma once
#include <string>
#include "lists.hpp"

template <class T> int linearSearch(const T* a, int n, const T& key) {
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}

template <class T> int binarySearch(const T* a, int n, const T& key) {   // a must be sorted
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

// Hash table with chaining (string keys)
template <class V> class HashTable {
    struct Pair { std::string key; V value; };
    static const int N = 101;
    LinkedList<Pair> bucket[N];
    static int index(const std::string& k) {
        unsigned h = 0;
        for (unsigned char c : k) h = h * 31 + c;
        return h % N;
    }
public:
    V* find(const std::string& k) {
        for (auto* p = bucket[index(k)].head; p; p = p->next)
            if (p->value.key == k) return &p->value.value;
        return nullptr;
    }
    void put(const std::string& k, const V& v) {
        if (V* old = find(k)) *old = v; else bucket[index(k)].pushFront({k, v});
    }
};
