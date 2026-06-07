// #include "optimization.h"
#include <iostream>
#include <queue>
#include <vector>

const long long inf = 1000000000000000000;

struct Vertex {
    int id;
    long long w;
};

void SPFA(int n, int s, std::vector<std::vector<Vertex>> &g, std::vector<long long> &dist) {
    std::queue<Vertex> q;
    std::vector<bool> inQueue(n + 1, false);
    dist[s] = 0LL;
    q.push({s, 0LL});
    inQueue[s] = true;

    while(!q.empty()) {
        Vertex v = q.front();
        q.pop();
        inQueue[v.id] = false;
        for (Vertex u : g[v.id]) {
            if (dist[u.id] > dist[v.id] + u.w) {
                dist[u.id] = dist[v.id] + u.w;
                if (!inQueue[u.id]) {
                    q.push({u.id, dist[u.id]});
                    inQueue[u.id] = true;
                }
            }
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    int n, m, s, t;
    std::cin >> n >> m >> s >> t;

    std::vector<std::vector<Vertex>> g(n + 1);
    std::vector<long long> dist(n + 1, inf);

    for (int i = 0; i < m; ++i) {
        int a, b;
        long long w;
        std::cin >> a >> b >> w;
        g[a].push_back({b, w});
    }

    SPFA(n, s, g, dist);

    if (dist[t] == inf) {
        std::cout << inf << '\n';
    } else {
        std::cout << dist[t] << '\n';
    }
}   