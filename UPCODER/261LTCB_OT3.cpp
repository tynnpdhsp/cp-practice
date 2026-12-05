// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice
// Đúng 4/5 testcase

#include <iostream>
using namespace std;

struct TM {
    string ma;
    int tl;
};

int main() {
    int n, s, q, k;
    char d;
    TM a[105];
    cin >> n >> s >> q;

    for (int i = 1; i <= n; i++)
        cin >> a[i].ma >> a[i].tl;

    int pos = s, sum = 0;
    for (int i = 0; i < q; i++) {
        cin >> d >> k;
        k %= n;

        if (d == 'R')
            pos = (pos - 1 + k) % n + 1;
        else
            pos = (pos - 1 - k + n) % n + 1;

        sum += a[pos].tl;
    }

    cout << a[pos].ma << " " << sum;
    return 0;
}
