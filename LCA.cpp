#include <iostream>
#include <vector>

std::vector<std::vector<std::pair<int, int>>> g;
std::vector<std::vector<int>> up;
std::vector<int> distance;
std::vector<int> depth;

void dfs(int v, int p) {
    up[v][0] = p;
    for (int i = 1; i < 20; ++i) {
        up[v][i] = up[up[v][i - 1]][i - 1];
    }
    for (auto [u, w] : g[v]) {
        if (u != p) {
            depth[u] = depth[v] + 1;
            distance[u] = distance[v] + w;
            dfs(u, v);
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) {
        std::swap(u, v);
    }
    int delta = depth[u] - depth[v];

    for (int i = 0; i < 20; ++i) {
        if ((delta >> i) & 1) {
            u = up[u][i];
        }
    }

    if (u == v) {
        return u;
    }

    for (int i = 19; i >=0; --i) {
        if (up[v][i] != up[u][i]) {
            u = up[u][i];
            v = up[u][i];
        }
    }
    return up[u][0];
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    int n;
    std::cin >> n;

    g.resize(n);
    depth.resize(n, 0);
    distance.resize(n, 0);
    up.resize(n, std::vector<int>(20, 0));

    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    dfs(0, 0);

    int m;
    std::cin >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        int lca_res = lca(u, v);
        std::cout << distance[u] + distance[v] - 2 * distance[lca_res] << '\n';
    }    
    
}