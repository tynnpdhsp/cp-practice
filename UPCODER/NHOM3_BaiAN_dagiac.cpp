// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int n;
long long x[MAXN], y[MAXN], s;

int main() {
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> x[i] >> y[i];

    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        s += x[i] * y[j] - x[j] * y[i];
    }

    s = abs(s);
    cout << s / 2 << (s % 2 ? ".5" : ".0");
    return 0;
}
