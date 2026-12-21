// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int dai = 1;
    int kq = 1;
    int k = 0;

    for (int i = 1; i < n; i++) {
        if (a[i] <= a[i-1]) {
            dai = i - k;
            kq = max(kq, dai);
            k = i;
        }

        if (i == n - 1) {
            dai = i - k + 1;
            kq = max(kq, dai);
        }
    }

    cout << kq;
    return 0;
}