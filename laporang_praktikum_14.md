# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1>
<p align="center">Hafis Saputra - 109082500087</p>

## Dasar Teori

### A. Graph

Graph adalah himpunan tidak kosong dari node (vertex) dan garis penghubung (edge). Dua node disebut bertetangga jika dihubungkan langsung oleh sebuah edge [1].

### B. Jenis Graph

Pada graph berarah, edge memiliki arah sehingga hubungan A ke B belum tentu berlaku dari B ke A. Pada graph tidak berarah, hubungan A dan B berlaku dua arah [1].

### C. Representasi Graph

Graph dapat direpresentasikan dengan matriks ketetanggaan (array dua dimensi) atau multi linked list. Praktikum ini memakai multi linked list, sehingga jumlah node dan edge dapat bertambah secara dinamis [1].

### D. Penelusuran Graph

Depth First Search (DFS) menelusuri satu jalur sedalam mungkin sebelum kembali ke percabangan. Breadth First Search (BFS) mengunjungi node tingkat demi tingkat menggunakan queue [1].

### E. Penerapan Graph pada C++

Program dibagi menjadi file header `graph.h`, file implementasi `graph.cpp`, dan file utama `main.cpp`. Tipe data node adalah `char` [1].

## Guided

### 1. Struktur Data Graph pada graph.h

```cpp
#ifndef GRAPH_H_INCLUDE
#define GRAPH_H_INCLUDE

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

File `graph.h` mendefinisikan struktur `ElmNode`, `ElmEdge`, dan `Graph` beserta prototype prosedurnya. Setiap node memiliki list edge yang menunjuk ke node tetangga.

## Unguided

### 1. ADT Graph Tidak Berarah pada graph.cpp

```cpp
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
```

`InsertNode()` menambahkan node di akhir list, `FindNode()` mencari node, dan `ConnectNode()` membuat edge dua arah. `PrintInfoGraph()` menampilkan setiap node beserta tetangganya.

### 2. Prosedur PrintDFS

```cpp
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
```

`PrintDFS()` mencetak node, menandainya, lalu memanggil dirinya untuk setiap tetangga yang belum dikunjungi.

### 3. Prosedur PrintBFS

```cpp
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
```

`PrintBFS()` memasukkan node awal ke queue, lalu mengeluarkan node terdepan satu per satu sambil memasukkan tetangga yang belum dikunjungi.

### 4. Program Utama main.cpp

```cpp
#include <iostream>
#include "graph.h"
using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    // Edge sesuai Gambar 14-14
    const char edges[10][3] = {"AB", "AC", "BD", "BE", "CF",
                               "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edges[i][0]), FindNode(G, edges[i][1]));
    }

    cout << "Adjacency List:" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS dari A : ";
    ResetVisited(G);
    PrintDFS(G, FindNode(G, 'A'));

    cout << "\nBFS dari A : ";
    PrintBFS(G, FindNode(G, 'A'));
    cout << endl;

    return 0;
}
```

Program membuat node A sampai H, menghubungkannya sesuai Gambar 14-14, lalu menampilkan adjacency list, DFS, dan BFS.

### 5. Hasil Output Program

**Output - Adjacency List, DFS, dan BFS.** Link foto output: [https://github.com/apinghapis29-code/modul-14/blob/01c6eb205f3ea41f2f0b67fae4137e1c02e9c2c0/Cuplikan%20layar%202026-12-21%20185833.png ]

```text
Adjacency List:
A : B C
B : A D E
C : A F G
D : B H
E : B H
F : C H
G : C H
H : D E F G

DFS dari A : A B D H E F C G 
BFS dari A : A B C D E F G H
```

DFS menghasilkan A B D H E F C G karena penelusuran turun sedalam mungkin terlebih dahulu. BFS menghasilkan A B C D E F G H karena node dikunjungi per tingkat. Keduanya sama dengan contoh pada modul [1].

## Kesimpulan

1. Graph tidak berarah dapat diimplementasikan dengan multi linked list, dengan setiap hubungan disimpan sebagai dua edge.
2. DFS menelusuri graph secara mendalam menggunakan rekursi.
3. BFS menelusuri graph secara melebar menggunakan queue.

## Referensi

[1] Tim Penyusun, *Modul 14: Graph*, Buku Ajar Praktikum Struktur Data, hlm. 102–111, t.t.
