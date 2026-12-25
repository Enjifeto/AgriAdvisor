#include "ui/demo_menu.hpp"
#include <chrono>
#include <cstdlib>
#include <random>
#include <iostream>
#include "core/input.hpp"
#include "core/rule_engine.hpp"
#include "dsa/searching.hpp"
#include "dsa/sorting.hpp"
#include "dsa/trees.hpp"
#include "dsa/graph.hpp"

// Function template: times one sorting algorithm on a copy of the input.
template <class F> void timeSort(const char *name, const ArrayList<int> &input, F sort) {
    ArrayList<int> a = input;
    auto start = std::chrono::steady_clock::now();
    sort(a.data(), a.size());
    std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;
    bool ok = true;
    for (int i = 1; i < a.size(); i++)
        if (a[i] < a[i - 1])
            ok = false;
    cout << name << ": " << ms.count() << " ms " << (ok ? "(sorted)" : "(FAILED)") << "\n";
}

// Compares the six sorting algorithms on the same random numbers.
void sortingDemo() {
    int n = number("How many numbers (10-20000): ", 10, 20000);
    std::mt19937 gen(1);
    ArrayList<int> a;
    for (int i = 0; i < n; i++)
        a.push(gen() % 100000);
    auto less = [](int x, int y) { return x < y; };
    timeSort("Bubble   ", a, [&](int *p, int s) { bubbleSort(p, s, less); });
    timeSort("Selection", a, [&](int *p, int s) { selectionSort(p, s, less); });
    timeSort("Insertion", a, [&](int *p, int s) { insertionSort(p, s, less); });
    timeSort("Merge    ", a, [&](int *p, int s) { mergeSort(p, s, less); });
    timeSort("Quick    ", a, [&](int *p, int s) { quickSort(p, s, less); });
    timeSort("Heap     ", a, [&](int *p, int s) { heapSort(p, s, less); });
}

// Builds a binary tree, BST and AVL tree from the problems; traverses, searches, deletes.
void treeDemo() {
    ArrayList<Problem> all = problems();
    BinaryTree<Problem> plain;
    BST<Problem> bst;
    AVL<Problem> avl;
    for (int i = 0; i < all.size(); i++) {
        plain.insert(all[i]);
        bst.insert(all[i]);
        avl.insert(all[i]);
    }
    cout << "Height (inserted in code order): binary " << plain.height() << ", BST " << bst.height()
         << ", AVL " << avl.height() << "\n";
    auto show = [](const Problem &p) { cout << p.code << " "; };
    const char *names[] = {"Preorder ", "Inorder  ", "Postorder"};
    for (int o = 0; o < 3; o++) {
        cout << "AVL " << names[o] << ": ";
        avl.traverse(o, show);
        cout << "\n";
    }
    Problem key{ask("Code to search: "), "", "", ""};
    const Problem *found = avl.search(key);
    cout << (found ? found->name + " (" + found->crop + ")" : "Not found") << "\n";
    if (found) {
        avl.remove(key);
        cout << "After deleting it from the tree: ";
        avl.traverse(1, show);
        cout << "\n";
    }
}

// Builds the graph crop -> symptom or condition -> problem, then runs BFS, DFS,
// connected components and Dijkstra's shortest path.
void graphDemo() {
    Graph<string> g;
    ArrayList<Problem> all = problems();
    Lines rules = load("rules.txt");
    for (int i = 0; i < rules.size(); i++) {
        Lines f = split(rules[i], '|');
        int at = binarySearch(all.data(), all.size(), Problem{f[2], "", "", ""});
        if (at < 0)
            continue;
        string crop = all[at].crop, problem = crop + " / " + all[at].name;
        Lines conds = split(f[3], ',');
        for (int k = 0; k < conds.size(); k++) { // stronger weight = cheaper edge
            Lines p = split(conds[k], ':');
            string node = crop + " / " + p[0];
            g.edge(crop, node);
            g.edge(node, problem, 101 - std::atoi(p[1].c_str()));
        }
    }
    if (!g.size())
        return;
    cout << "Connected components: " << g.components() << "\n";
    int start = g.vertex(pick("Start from crop", load("crops.txt")));
    auto print = [&](const char *title, const ArrayList<int> &order) {
        cout << title << ":\n";
        for (int i = 0; i < order.size(); i++)
            cout << "  " << g.vertices[order[i]] << "\n";
    };
    print("BFS", g.bfs(start));
    print("DFS", g.dfs(start));
    ArrayList<int> d = g.dijkstra(start);
    cout << "Weighted cost (Dijkstra):\n";
    for (int i = 0; i < d.size(); i++)
        if (d[i] >= 0)
            cout << "  " << d[i] << "  " << g.vertices[i] << "\n";
}

// Menu for the demonstrations.
void demo() {
    while (true) {
        cout << "\n1 Sorting  2 Trees  3 Graph  0 Back\n";
        int c = number("Choice: ", 0, 3);
        if (c == 0)
            return;
        if (c == 1)
            sortingDemo();
        else if (c == 2)
            treeDemo();
        else
            graphDemo();
    }
}
