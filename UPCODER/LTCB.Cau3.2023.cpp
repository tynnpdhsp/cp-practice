// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

struct ToaDo {
    int x, y;
};

int main() {
    int n, ans = 0;
    cin >> n;
    
    ToaDo a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i].x >> a[i].y;
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i].y == a[j].y) {
                ans++;
            }
        }
    }
    
    cout << ans;
    return 0;
}