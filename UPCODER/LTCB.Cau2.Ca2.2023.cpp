// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x, check[1001] = {};
    cin >> n;
    
    while (n--) {
        cin >> x;
        check[x]++;
    }
    
    int ans = 0;
    
    for (int i = 0; i < 1001; i++) {
        if (check[i] > 1) {
            ans++;
        }
    }
    
    cout << ans;
    return 0;
}