#pragma once
#include "lists.hpp"
#include "stack_queue.hpp"

template <class T> class Graph {
    struct Edge { int to, weight; };
    ArrayList<ArrayList<Edge>> adj;
    void dfsFrom(int u, ArrayList<bool>& seen, ArrayList<int>& out) const {
        seen[u] = true; out.push(u);
        for (int i = 0; i < adj[u].size(); i++)
            if (!seen[adj[u][i].to]) dfsFrom(adj[u][i].to, seen, out);
    }
    ArrayList<bool> unseen() const { ArrayList<bool> s; for (int i = 0; i < size(); i++) s.push(false); return s; }
public:
    ArrayList<T> vertices;
    int size() const { return vertices.size(); }
    int vertex(const T& v) {                       // find or add
        for (int i = 0; i < size(); i++) if (vertices[i] == v) return i;
        vertices.push(v); adj.push(ArrayList<Edge>());
        return size() - 1;
    }
    void edge(const T& a, const T& b, int w = 1) {
        int u = vertex(a), v = vertex(b);
        for (int i = 0; i < adj[u].size(); i++) if (adj[u][i].to == v) return;
        adj[u].push({v, w}); adj[v].push({u, w});
    }
    ArrayList<int> bfs(int start) const {
        ArrayList<int> out; ArrayList<bool> seen = unseen(); Queue<int> q;
        q.push(start); seen[start] = true;
        int u;
        while (q.pop(u)) {
            out.push(u);
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].to;
                if (!seen[v]) { seen[v] = true; q.push(v); }
            }
        }
        return out;
    }
    ArrayList<int> dfs(int start) const {
        ArrayList<int> out; ArrayList<bool> seen = unseen();
        dfsFrom(start, seen, out); return out;
    }
    int components() const {
        ArrayList<bool> seen = unseen(); ArrayList<int> out; int count = 0;
        for (int i = 0; i < size(); i++) if (!seen[i]) { count++; dfsFrom(i, seen, out); }
        return count;
    }
    ArrayList<int> dijkstra(int start) const {     // cheapest cost to every vertex, -1 = unreachable
        ArrayList<int> dist; ArrayList<bool> done = unseen();
        for (int i = 0; i < size(); i++) dist.push(-1);
        dist[start] = 0;
        while (true) {
            int u = -1;
            for (int i = 0; i < size(); i++)
                if (!done[i] && dist[i] >= 0 && (u < 0 || dist[i] < dist[u])) u = i;
            if (u < 0) return dist;
            done[u] = true;
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].to, d = dist[u] + adj[u][i].weight;
                if (dist[v] < 0 || d < dist[v]) dist[v] = d;
            }
        }
    }
};
