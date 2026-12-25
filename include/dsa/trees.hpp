#pragma once
#include "stack_queue.hpp"

template <class T> class BinaryTree {
protected:
    struct Node { T value; Node *left = nullptr, *right = nullptr; int height = 1; };
    Node* root = nullptr;
    static void destroy(Node* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }
    static Node* find(Node* n, const T& v) {
        if (!n || n->value == v) return n;
        Node* l = find(n->left, v);
        return l ? l : find(n->right, v);
    }
    template <class F> static void walk(Node* n, int order, F& visit) {   // 0 pre, 1 in, 2 post
        if (!n) return;
        if (order == 0) visit(n->value);
        walk(n->left, order, visit);
        if (order == 1) visit(n->value);
        walk(n->right, order, visit);
        if (order == 2) visit(n->value);
    }
    static int depth(Node* n) {
        if (!n) return 0;
        int l = depth(n->left), r = depth(n->right);
        return 1 + (l > r ? l : r);
    }
public:
    BinaryTree() = default;
    BinaryTree(const BinaryTree&) = delete;
    virtual ~BinaryTree() { destroy(root); }
    virtual void insert(const T& v) {             // first free place, level by level
        Node* fresh = new Node{v};
        if (!root) { root = fresh; return; }
        Queue<Node*> q; q.push(root);
        Node* n;
        while (q.pop(n)) {
            if (!n->left) { n->left = fresh; return; }
            if (!n->right) { n->right = fresh; return; }
            q.push(n->left); q.push(n->right);
        }
    }
    virtual void remove(const T& v) {             // replace with the deepest node
        Node* target = find(root, v);
        if (!target) return;
        Queue<Node**> q; q.push(&root);
        Node** last = &root;
        while (q.pop(last)) {
            if ((*last)->left) q.push(&(*last)->left);
            if ((*last)->right) q.push(&(*last)->right);
        }
        target->value = (*last)->value;
        delete *last; *last = nullptr;
    }
    virtual const T* search(const T& v) const { Node* n = find(root, v); return n ? &n->value : nullptr; }
    template <class F> void traverse(int order, F visit) const { walk(root, order, visit); }
    int height() const { return depth(root); }
};

template <class T> class BST : public BinaryTree<T> {
protected:
    using Node = typename BinaryTree<T>::Node;
    virtual void fix(Node*&) {}                    // AVL overrides this
    void insertAt(Node*& n, const T& v) {
        if (!n) { n = new Node{v}; return; }
        if (v < n->value) insertAt(n->left, v);
        else if (n->value < v) insertAt(n->right, v);
        else return;
        fix(n);
    }
    void removeAt(Node*& n, const T& v) {
        if (!n) return;
        if (v < n->value) removeAt(n->left, v);
        else if (n->value < v) removeAt(n->right, v);
        else if (n->left && n->right) {
            Node* s = n->right;
            while (s->left) s = s->left;
            n->value = s->value;
            removeAt(n->right, n->value);
        } else {
            Node* old = n;
            n = n->left ? n->left : n->right;
            delete old; return;
        }
        fix(n);
    }
public:
    void insert(const T& v) override { insertAt(this->root, v); }
    void remove(const T& v) override { removeAt(this->root, v); }
    const T* search(const T& v) const override {
        Node* n = this->root;
        while (n) {
            if (v < n->value) n = n->left;
            else if (n->value < v) n = n->right;
            else return &n->value;
        }
        return nullptr;
    }
};

template <class T> class AVL : public BST<T> {
    using Node = typename BST<T>::Node;
    static int h(Node* n) { return n ? n->height : 0; }
    static void update(Node* n) { n->height = 1 + (h(n->left) > h(n->right) ? h(n->left) : h(n->right)); }
    static void rotateRight(Node*& n) { Node* l = n->left; n->left = l->right; l->right = n; update(n); update(l); n = l; }
    static void rotateLeft(Node*& n) { Node* r = n->right; n->right = r->left; r->left = n; update(n); update(r); n = r; }
    void fix(Node*& n) override {
        update(n);
        int balance = h(n->left) - h(n->right);
        if (balance > 1) { if (h(n->left->left) < h(n->left->right)) rotateLeft(n->left); rotateRight(n); }
        else if (balance < -1) { if (h(n->right->right) < h(n->right->left)) rotateRight(n->right); rotateLeft(n); }
    }
};
