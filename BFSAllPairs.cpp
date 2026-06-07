#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int inf = 1e9;

void bfs(int n, int root, std::vector<std::vector<int>> &g, std::vector<std::vector<int>> &dist) {
    std::vector<bool> visited(n + 1, false);
    std::queue<int> q;
    dist[root][root] = 0;
    visited[root] = true;
    q.push(root);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u : g[v]) {
            if (!visited[u]) {
                visited[u] = true;
                dist[root][u] = dist[root][v] + 1;
                q.push(u);
            }
        }
    }

}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> dist(n + 1, std::vector<int>(n + 1));
    std::vector<std::vector<int>> g(n + 1);

    for (int i = 0; i < m; ++i) {
        int b, e;
        std::cin >> b >> e;
        g[b].push_back(e);
        g[e].push_back(b);
    }

    for (int i = 1; i <= n; ++i) {
        bfs(n, i, g, dist);
    }

    int sum = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            sum += dist[i][j];
        }
    }

    std::cout << sum / 2 << '\n';
}