// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int k, q;
unsigned long long mask;

int main() {
    cin >> k >> mask >> q;
    mask &= (1ULL << k) - 1;

    for (int i = 0; i < q; i++) {
        int id = -1;
        if (mask) {
            id = __builtin_ctzll(mask);
            mask &= mask - 1;
        }

        if (i > 0)
            cout << " ";
        cout << id;
    }
    return 0;
}
