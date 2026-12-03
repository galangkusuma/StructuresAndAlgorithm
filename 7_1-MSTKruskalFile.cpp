// Format file input yaitu:
// jumlah_simpul jumlah_sisi
// asal tujuan bobot
#include <iostream>
#include <algorithm>
#include <fstream>
using namespace std;

struct Edge {
    int u, v, weight;
};

int parent[100];

// Mencari parent dari simpul
int find(int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = find(parent[x]);
}

// Menggabungkan dua kelompok
void unite(int x, int y) {
    parent[find(x)] = find(y);
}

int main() {
    int V, E;
    Edge edges[500];

    ifstream input("input.txt");
    if (!input.is_open()) {
        cout << "Gagal membuka file input.txt";
        return 1;
    }

    input >> V >> E;
    for (int i = 0; i < E; i++) {
        input >> edges[i].u
              >> edges[i].v
              >> edges[i].weight;
    }
    input.close();

    if (V < 1 || E < 0 || E > 500) {
        cout << "Data pada input.txt tidak valid.";
        return 1;
    }

    // Inisialisasi parent
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    // Urutkan sisi berdasarkan bobot
    sort(edges, edges + E,
        [](Edge a, Edge b) {
            return a.weight < b.weight;
        });

    int total = 0;
    int count = 0;

    cout << "\nSisi yang dipilih:\n";

    // Proses Kruskal
    for (int i = 0; i < E; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        if (find(u) != find(v)) {
            unite(u, v);

            cout << u << " - " << v
                 << " : " << w << endl;

            total += w;
            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count == V - 1) {
        cout << "\nTotal bobot MST: " << total;
    } else {
        cout << "\nGraf tidak terhubung.";
    }

    return 0;
}