#include <iostream>
#include <vector>
#include <bitset> 

int n;

void floyd(std::vector<std::bitset<2000>>& g) {
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if(g[v][u]) {
                g[v] |= g[u];
            }
        }
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);   

    std::cin >> n;
    std::vector<std::bitset<2000>> g(n);
    for (int i = 0; i < n; i++) {
        std::string s;
        std::cin >> s;
        for (int j = 0; j < n; j++) {
            bool bit = (s[j] == '1');
            g[i][j] = bit;
        }
    }

    floyd(g);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::cout << g[i][j];
        }
        std::cout << '\n';
    }


}