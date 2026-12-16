#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    int n;
    cin >> n;

    double total = 0;
    for (int i = 0; i < n; ++i) {
        int p;
        cin >> p;
        total += p;
    }

    double result = total / n;
    cout << fixed << setprecision(9) << result << endl;

    return 0;
}
