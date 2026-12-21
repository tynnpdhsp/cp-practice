// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n, x; 
    cin >> n;

    int cnt = 0;

    for (int i = n; i >= 0; i--) {
        cin >> x;

        if (x == 0) {
            continue;
        }

        if (x < 0) {
            if (cnt == 0) {
                cout << "-";
            } else {
                cout << " - ";
            }

            x = -x;
        } else {
            if (cnt > 0) {
                cout << " + ";
            } 
        }

        if (x != 1 || i == 0) {
            cout << x;
        }

        if (i == 1) {
            cout << "x";
        }

        if (i > 1) {
            cout << "x^" << i;
        }

        cnt++;
    }

    return 0;
}