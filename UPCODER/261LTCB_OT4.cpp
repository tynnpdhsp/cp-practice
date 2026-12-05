// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice
// Đúng 1/5 testcase

#include <iostream>
using namespace std;

struct TR {
    string ma;
    int qua;
    bool nhan;
};

int main() {
    int n, s, q, k;
    char d;
    TR a[105];
    cin >> n >> s >> q;

    for (int i = 0; i < n; i++) {
        cin >> a[i].ma >> a[i].qua;
        a[i].nhan = false;
    }

    int pos = s, sum = 0, cnt = 0;
    for (int i = 0; i < q; i++) {
        cin >> d >> k;
        k %= n;

        if (d == 'R')
            pos = (pos + k) % n;
        else
            pos = (pos - k + n) % n;

        if (!a[pos].nhan) {
            a[pos].nhan = true;
            sum += a[pos].qua;
            cnt++;
        }
    }

    cout << sum << " " << cnt << " " << a[pos].ma;
    return 0;
}
