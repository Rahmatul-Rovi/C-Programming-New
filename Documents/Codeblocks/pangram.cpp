#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

int main() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    if (n < 26) {
        cout << "NO" << endl;
        return 0;
    }

    vector<bool> alphabet(26, false);

    for (char c : s) {
        c = tolower(c);
        alphabet[c - 'a'] = true;
    }

    for (bool present : alphabet) {
        if (!present) {
            cout << "NO" << endl;
            return 0;
        }
    }

    cout << "YES" << endl;
    return 0;
}
