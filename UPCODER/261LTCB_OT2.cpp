// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

struct GH {
    string ma;
    int ln;
};

int main() {
    int n;
    GH a[105];
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i].ma >> a[i].ln;

    int pos = 0, ans = a[0].ln + a[1].ln;
    for (int i = 1; i < n; i++) {
        int sum = a[i].ln + a[(i + 1) % n].ln;
        if (sum > ans) {
            ans = sum;
            pos = i;
        }
    }

    cout << a[pos].ma << " " << a[(pos + 1) % n].ma << " " << ans;
    return 0;
}
