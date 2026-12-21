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
