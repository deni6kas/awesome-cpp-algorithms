#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int inf = 1e9;

struct Vertex {
    int id;
    int dist;
    bool operator<(const Vertex &other) const {
        return (dist < other.dist);
    }
    bool operator>(const Vertex &other) const {
        return (dist > other.dist);
    }
    bool operator==(const Vertex &other) const {
        return dist == other.dist;
    }
};

void dejikstra(int n, int s, std::vector<std::vector<Vertex>> &g, std::vector<int> &distance) {
    std::priority_queue<Vertex, std::vector<Vertex>, std::greater<Vertex>> pq;
    std::vector<bool> visited(n + 1, false);
    distance[s] = 0;
    pq.push({s, 0});

    while (!pq.empty()) {
        Vertex vertex = pq.top();
        pq.pop();
        if (visited[vertex.id]) {
            continue;
        }
        visited[vertex.id] = true;
        for (Vertex u : g[vertex.id]) {
            if (distance[u.id] > distance[vertex.id] + u.dist) {
                distance[u.id] = distance[vertex.id] + u.dist;
                pq.push({u.id, distance[u.id]});
            }
        }
    }
}

int main() {
    int n, m;
    int s, t;

    std::cin >> n >> m;
    std::cin >> s >> t;

    std::vector<std::vector<Vertex>> g(n + 1);
    std::vector<int> distance(n + 1, inf);

    for (int i = 0; i < m; ++i) {
        int b, e, w;
        std::cin >> b >> e >> w;

        g[b].push_back({e, w});
        g[e].push_back({b, w});
    }

    dejikstra(n, s, g, distance);
    if (distance[t] == inf) {
        std::cout << -1 << '\n';
    } else {
        std::cout << distance[t] << '\n';
    }
}