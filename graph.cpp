#include <iostream>
#include <queue>
#include "graph.h"
using namespace std;

void CreateGraph(Graph &G) {
    G.first = NULL;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = NULL;
    return E;
}

// Node baru ditambahkan di akhir list
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = AllocateNode(X);
    if (G.first == NULL) {
        G.first = P;
        return;
    }
    adrNode Q = G.first;
    while (Q->Next != NULL) {
        Q = Q->Next;
    }
    Q->Next = P;
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) {
        P = P->Next;
    }
    return P;
}

// Menambahkan satu arah edge (N1 -> N2) di akhir list edge
static void AddEdge(adrNode N1, adrNode N2) {
    adrEdge E = AllocateEdge(N2);
    if (N1->firstEdge == NULL) {
        N1->firstEdge = E;
        return;
    }
    adrEdge Q = N1->firstEdge;
    while (Q->Next != NULL) {
        Q = Q->Next;
    }
    Q->Next = E;
}

// Graph tidak berarah: edge dibuat dua arah
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        AddEdge(N1, N2);
        AddEdge(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        cout << P->info << " :";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            cout << " " << E->Node->info;
        }
        cout << endl;
    }
}

void ResetVisited(Graph G) {
    for (adrNode P = G.first; P != NULL; P = P->Next) {
        P->visited = 0;
    }
}

// DFS rekursif. Panggil ResetVisited(G) sebelum memanggil prosedur ini.
void PrintDFS(Graph G, adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }
    N->visited = 1;
    cout << N->info << " ";
    for (adrEdge E = N->firstEdge; E != NULL; E = E->Next) {
        PrintDFS(G, E->Node);
    }
}

// BFS menggunakan queue
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        return;
    }
    ResetVisited(G);
    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);
    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";
        for (adrEdge E = P->firstEdge; E != NULL; E = E->Next) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
        }
    }
}
