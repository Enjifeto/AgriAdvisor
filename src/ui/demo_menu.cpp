#include "ui/demo_menu.hpp"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include "core/input.hpp"
#include "core/rule_engine.hpp"
#include "dsa/searching.hpp"
#include "dsa/sorting.hpp"
#include "dsa/trees.hpp"
#include "dsa/graph.hpp"

// Function template: times one sorting algorithm on a copy of the input.
template <class F> void timeSort(const char *name, const char *cpx, const ArrayList<int> &input, F sort) {
    ArrayList<int> a = input;
    auto start = std::chrono::steady_clock::now();
    sort(a.data(), a.size());
    std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;
    bool ok = true;
    for (int i = 1; i < a.size(); i++)
        if (a[i] < a[i - 1])
            ok = false;
    cout << "  " << std::left << std::setw(11) << name << std::setw(12) << cpx
         << std::right << std::setw(9) << std::fixed << std::setprecision(2) << ms.count()
         << " ms  " << (ok ? "[OK]" : "[FAILED]") << "\n";
}

// Compares the six sorting algorithms on the same random numbers.
void sortingDemo() {
    int n = number("How many numbers (10-20000): ", 10, 20000);
    std::mt19937 gen(1);
    ArrayList<int> a;
    a.reserve(n);
    for (int i = 0; i < n; i++)
        a.push(gen() % 100000);
    auto less = [](int x, int y) { return x < y; };
    cout << "\n  Algorithm  Complexity        Time  Status\n"
         << "  ------------------------------------------\n";
    timeSort("Bubble",    "O(n^2)",     a, [&](int *p, int s) { bubbleSort(p, s, less); });
    timeSort("Selection", "O(n^2)",     a, [&](int *p, int s) { selectionSort(p, s, less); });
    timeSort("Insertion", "O(n^2)",     a, [&](int *p, int s) { insertionSort(p, s, less); });
    timeSort("Merge",     "O(n log n)", a, [&](int *p, int s) { mergeSort(p, s, less); });
    timeSort("Quick",     "O(n log n)", a, [&](int *p, int s) { quickSort(p, s, less); });
    timeSort("Heap",      "O(n log n)", a, [&](int *p, int s) { heapSort(p, s, less); });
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
        if (f.size() != 4)
            continue;
        int at = binarySearch(all.data(), all.size(), Problem{f[2], "", "", ""});
        if (at < 0)
            continue;
        string crop = all[at].crop, problem = crop + " / " + all[at].name;
        Lines conds = split(f[3], ',');
        for (int k = 0; k < conds.size(); k++) { // stronger weight = cheaper edge
            Lines p = split(conds[k], ':');
            if (p.size() != 2)
                continue;
            int w = std::atoi(p[1].c_str());
            int cost = w > 100 ? 1 : 101 - w;
            string node = crop + " / " + p[0];
            g.edge(crop, node);
            g.edge(node, problem, cost);
        }
    }
    if (!g.size()) {
        cout << "No rules available to build the graph.\n";
        return;
    }
    cout << "Connected components: " << g.components() << "\n";
    Lines allCrops = load("crops.txt"), activeCrops;
    for (int i = 0; i < allCrops.size(); i++)
        if (linearSearch(g.vertices.data(), g.vertices.size(), allCrops[i]) >= 0)
            activeCrops.push(allCrops[i]);
    if (!activeCrops.size()) {
        cout << "No connected crops to explore.\n";
        return;
    }
    int start = g.vertex(pick("Start from crop", activeCrops));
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
