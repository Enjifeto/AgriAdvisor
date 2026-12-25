#include <cassert>
#include <iostream>
#include <random>
#include "dsa/lists.hpp"
#include "dsa/stack_queue.hpp"
#include "dsa/sorting.hpp"
#include "dsa/searching.hpp"
#include "dsa/trees.hpp"
#include "dsa/graph.hpp"

template <class S> void testSort(S sort) {
    std::mt19937 g(7);
    for (int n = 0; n < 60; n++) {
        ArrayList<int> a; long sum = 0;
        for (int i = 0; i < n; i++) { a.push(g() % 20); sum += a[i]; }
        sort(a.data(), n);
        for (int i = 0; i < n; i++) { sum -= a[i]; if (i) assert(a[i - 1] <= a[i]); }
        assert(sum == 0);
    }
}
int main() {
    auto less = [](int x, int y) { return x < y; };
    testSort([&](int* a, int n) { bubbleSort(a, n, less); });
    testSort([&](int* a, int n) { selectionSort(a, n, less); });
    testSort([&](int* a, int n) { insertionSort(a, n, less); });
    testSort([&](int* a, int n) { mergeSort(a, n, less); });
    testSort([&](int* a, int n) { quickSort(a, n, less); });
    testSort([&](int* a, int n) { heapSort(a, n, less); });

    int s[] = {1, 3, 5, 7};
    assert(binarySearch(s, 4, 7) == 3 && binarySearch(s, 4, 4) == -1 && linearSearch(s, 4, 5) == 2);

    Stack<int, 2> st; int v;
    st.push(1); st.push(2); st.push(3);
    assert(st.pop(v) && v == 3 && st.pop(v) && v == 2 && !st.pop(v));
    Queue<int> q; q.push(1); q.push(2);
    assert(q.pop(v) && v == 1 && q.pop(v) && v == 2 && !q.pop(v));
    LinkedList<int> l; l.pushFront(1); l.pushFront(2);
    assert(l.remove(1) && !l.contains(1) && l.contains(2));
    StaticList<int, 1> fixed; assert(fixed.push(1) && !fixed.push(2));
    HashTable<int> h; h.put("a", 1); h.put("a", 2); assert(*h.find("a") == 2 && !h.find("b"));

    BinaryTree<int> bt; BST<int> bst; AVL<int> avl;
    for (int i = 1; i <= 100; i++) { bt.insert(i); bst.insert(i); avl.insert(i); }
    assert(bst.height() == 100 && avl.height() <= 8 && bt.height() == 7);
    for (int i = 1; i <= 100; i += 2) { bt.remove(i); bst.remove(i); avl.remove(i); }
    for (int i = 1; i <= 100; i++) {
        bool even = i % 2 == 0;
        assert(!!bt.search(i) == even && !!bst.search(i) == even && !!avl.search(i) == even);
    }
    assert(avl.height() <= 7);

    Graph<int> g; g.edge(0, 1, 5); g.edge(0, 2, 1); g.edge(2, 1, 1); g.vertex(9);
    assert(g.components() == 2 && g.bfs(0).size() == 3 && g.dfs(0).size() == 3);
    assert(g.dijkstra(0)[g.vertex(1)] == 2);
    std::cout << "All tests passed.\n";
}
