#include <iostream>
#include <string>
#include <vector>
#include <functional>

std::vector<long long> power_base;
std::vector<long long> hashes;

long long MOD = 1e9 + 7;
long long BASE = 41;

void precount() {
    int max_power = 100000 + 10;
    power_base.resize(max_power);
    power_base[0] = 1;
    for (int i = 1; i <= max_power; ++i) {
        power_base[i] = power_base[i - 1] * BASE % MOD;
    }
}

void hash_it(const std::string &input) {
    int n = input.size();
    hashes.assign(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        long long coded = input[i - 1] - 'a' + 1;
        hashes[i] = (hashes[i - 1] * BASE + coded) % MOD;
    }
}

long long get_hash(int l, int r) {
    return (hashes[r] - hashes[l - 1] * power_base[r - l + 1] % MOD + MOD) % MOD;
}

int x = (precount(), 0);

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    std::string input;
    std::cin >> input;

    hash_it(input);

    int n;
    std::cin >> n;

    
    for (int i = 0; i < n; i++) {
        int a, b, c, d;
        std::cin >> a >> b >> c >> d;
        if (get_hash(a, b) == get_hash(c, d)) {
            std::cout << "Yes\n"; 
        } else {
            std::cout << "No\n";
        }
        std::cout << input.substr(a - 1, b - a + 1) << " VS " << input.substr(c - 1, d - c + 1) << '\n';
    }

}