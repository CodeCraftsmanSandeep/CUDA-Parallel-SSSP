#pragma once

// Directed weighted edge used by every SSSP variant.
struct Edge {
    int u;
    int v;
    long long int w;
};

// Adjacency-list node. Slot 0 of each CPU list stores the out-degree in `v`.
struct EdgeNode {
    int v;
    long long int w;
};

// Dynamic-graph query: '+' inserts a batch of edges, '?' asks for distances.
struct Queries {
    char command;
    int n;
    union {
        int* verticesToKnow;
        Edge* edgesToAdd;
    } data;
};
