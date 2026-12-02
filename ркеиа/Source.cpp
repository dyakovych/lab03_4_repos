#include <iostream>
#include <iomanip>
using namespace std;

const int N = 7;               // кількість вершин (a..g)
const int INF = 1000000000;

struct Edge { int from, to, w; };

int main()
{
    const char names[N] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g' };

    // ВПИШИ СВОЇ РЕБРА ВАРІАНТА 9: { звідки, куди, вага }
    // індекси: a=0, b=1, c=2, d=3, e=4, f=5, g=6
    // Для неорієнтованого графа додай ребро в обидва боки.
    Edge edges[] = {
        { 0, 3, 1 },    // приклад: a -> d = 1
        { 3, 1, 16 },   // приклад: d -> b = 16
        { 1, 2, 2 },    // приклад: b -> c = 2
        { 2, 4, 3 },    // приклад: c -> e = 3
        { 4, 6, 6 },    // приклад: e -> g = 6
    };
    const int edgeCount = sizeof(edges) / sizeof(edges[0]);

    int d[N][N];
    int next[N][N];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            d[i][j] = (i == j) ? 0 : INF;
            next[i][j] = -1;
        }

    for (int e = 0; e < edgeCount; e++)
    {
        int u = edges[e].from, v = edges[e].to, w = edges[e].w;
        if (w < d[u][v])
        {
            d[u][v] = w;
            next[u][v] = v;
        }
    }

    // Алгоритм Флойда
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                {
                    d[i][j] = d[i][k] + d[k][j];
                    next[i][j] = next[i][k];
                }

    cout << "Shortest distances matrix (Floyd):\n    ";
    for (int j = 0; j < N; j++)
        cout << setw(4) << names[j];
    cout << "\n";

    for (int i = 0; i < N; i++)
    {
        cout << setw(3) << names[i] << " ";
        for (int j = 0; j < N; j++)
        {
            if (d[i][j] == INF) cout << setw(4) << "inf";
            else cout << setw(4) << d[i][j];
        }
        cout << "\n";
    }

    // Шлях між двома вершинами
    int s = 0, t = 6;   // a -> g

    cout << "\nShortest distance " << names[s] << " -> " << names[t] << " = ";
    if (d[s][t] == INF)
    {
        cout << "no path\n";
        return 0;
    }
    cout << d[s][t] << "\n";

    cout << "Path: " << names[s];
    for (int v = s; v != t; )
    {
        v = next[v][t];
        cout << " -> " << names[v];
    }
    cout << "\n";

    return 0;
}