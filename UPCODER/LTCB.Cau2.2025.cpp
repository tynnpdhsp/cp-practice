// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n, x, kq;
    cin >> n;

    if (n == 0) {
        kq = 0;
    } else {
        kq = 1;
    }

    while (n != 0) {
        x = n % 10;

        if (x != 0) {
            kq *= x;
        }

        n /= 10;
    }

    cout << kq;
    return 0;
}