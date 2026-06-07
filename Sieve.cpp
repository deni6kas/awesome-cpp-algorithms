#include <iostream> 
#include <vector> 
#include <algorithm>

std::vector<bool> isPrime(1299710, true);
std::vector<int> primes;

void sieve() {
    int n = (int)isPrime.size() - 1;

    if (n >= 0) isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;
    
    for (int i = 2; i * i <= n; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    } 
}

void get_primes() {
    for (int i = 2; i < (int)isPrime.size(); ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
}

bool x = (sieve(), false);
bool y = (get_primes(), false);

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);
    
    int n;
    std::cin >> n;
    
    for (int i = 0; i < n; ++i) {
        int ask;
        std::cin >> ask;
        if (i != n - 1) {
            std::cout << primes[ask - 1] << ' ';
        } else {
            std::cout << primes[ask - 1] << '\n';
        }
    }
}