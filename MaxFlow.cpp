#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

struct Edge {
    int to;
    long long capacity;
    int reversed;
    long long initial_capacity;
    int index;
};

std::vector<std::vector<Edge>> g;
int n, m;

void add_edge(int u, int v, long long cap, int index) {
    g[u].push_back({v, cap, (int)g[v].size(), cap, index});
    g[v].push_back({u, 0, (int)g[u].size() - 1, 0, 0});
}


bool bfs(int s, int t, std::vector<std::pair<int, int>> &parent) {
    std::fill(parent.begin(), parent.end(), std::make_pair(-1, -1));
    std::queue<int> q;
    q.push(s);
    parent[s] = {-2, -1};

    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int i = 0; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.capacity > 0 && parent[e.to].first == -1) {
                parent[e.to] = {v, i};
                if (e.to == t) return true;
                q.push(e.to);
            }
        }
    }
    return false;
}

long long find_path(int v, int t, long long flow, std::vector<int>& path_edges, std::vector<bool>& used) {
    if (v == t) return flow;
    used[v] = true;
    for (auto& e : g[v]) {
        long long real_flow = e.initial_capacity - e.capacity; 
        if (!used[e.to] && real_flow > 0 && e.index > 0) {
            long long pushed = find_path(e.to, t, std::min(flow, real_flow), path_edges, used);
            if (pushed > 0) {
                path_edges.push_back(e.index);
                e.capacity += pushed;
                return pushed;
            }
        }
    }
    return 0;
}


long long maxflow(int s, int t) {
    std::vector<std::pair<int, int>> parent(n + 1);
    long long flow = 0;

    while (bfs(s, t, parent)) {
        long long push = 2e18;

        for (int v = t; v != s; v = parent[v].first) {
            push = std::min(push, g[parent[v].first][parent[v].second].capacity);
        }

        flow += push;
        for (int v = t; v != s; v = parent[v].first) {
            int u = parent[v].first;
            int idx = parent[v].second;
            g[u][idx].capacity -= push;
            g[v][g[u][idx].reversed].capacity += push;
        }
    }
    return flow;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    std::cin >> n >> m;
    g.assign(n + 1, {});

    for (int i = 1; i <= m; ++i) {
        int u, v; long long cap;
        std::cin >> u >> v >> cap;
        add_edge(u, v, cap, i);
    }

    long long result = maxflow(1, n);

    std::vector<std::vector<long long>> result_paths;

    while (true) {
        std::vector<int> path_edges;
        std::vector<bool> vis(n + 1, false);
        
        long long p_flow = find_path(1, n, 2e18, path_edges, vis);
        
        if (p_flow <= 0) break;

        std::reverse(path_edges.begin(), path_edges.end());
        
        std::vector<long long> current_res;
        current_res.push_back(p_flow);
        current_res.push_back((long long)path_edges.size());
        for (int idx : path_edges) current_res.push_back((long long)idx);
        
        result_paths.push_back(current_res);
    }

    std::cout << result_paths.size() << "\n";
    for (const auto& row : result_paths) {
        for (size_t i = 0; i < row.size(); ++i) {
            std::cout << row[i] << (i == row.size() - 1 ? "" : " ");
        }
        std::cout << "\n";
    }
}