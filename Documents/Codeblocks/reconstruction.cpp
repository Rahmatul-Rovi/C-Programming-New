#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

const int MOD = 998244353;

int main() {
    int t;
    std::cin >> t;

    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::string s;
        std::cin >> s;
        std::vector<long long> b(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> b[i];
        }

        bool possible = true;
        std::vector<long long> prefix(n), suffix(n);

        // Calculate prefix sums
        if (s[0] == 'P') prefix[0] = b[0];
        for (int i = 1; i < n; ++i) {
            if (s[i] == 'P') {
                prefix[i] = b[i];
            } else {
                prefix[i] = prefix[i-1];
            }
        }

        // Calculate suffix sums
        if (s[n-1] == 'S') suffix[n-1] = b[n-1];
        for (int i = n - 2; i >= 0; --i) {
            if (s[i] == 'S') {
                suffix[i] = b[i];
            } else {
                suffix[i] = suffix[i+1];
            }
        }

        int countP = std::count(s.begin(), s.end(), 'P');
        int countS = std::count(s.begin(), s.end(), 'S');
        int countQ = std::count(s.begin(), s.end(), '?');

        long long ways = 1;

        for (int i = 0; i < n; ++i) {
            if (s[i] == '?') {
                bool canP = true, canS = true;

                if (i > 0 && s[i-1] == 'P' && prefix[i-1] > b[i]) {
                    canP = false;
                }

                if (i < n-1 && s[i+1] == 'S' && suffix[i+1] < b[i]) {
                    canS = false;
                }

                if (canP && canS) {
                    ways = (ways * 2) % MOD;
                } else if (!canP && !canS) {
                    possible = false;
                    break;
                }
            }
        }

        if (!possible) {
            std::cout << 0 << std::endl;
        } else {
            std::cout << ways << std::endl;
        }
    }

    return 0;
}
