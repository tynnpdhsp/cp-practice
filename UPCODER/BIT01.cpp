// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int q, type, x;
unsigned long long mask;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> q;
    while (q--) {
        cin >> type >> x;
        if (type == 1)
            mask |= 1ULL << x;
        else if (type == 2)
            mask &= ~(1ULL << x);
        else if (type == 3)
            mask ^= 1ULL << x;
        else
            cout << ((mask >> x) & 1 ? "ON" : "OFF") << "\n";
    }

    cout << __builtin_popcountll(mask);
    return 0;
}
