// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, ans = 0;
    cin >> n >> k;
    
    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    for (int i = 0; i <= n - k; i++) {
        int check = 0;
        
        for (int j = i; j < i + k - 1; j++) {
            if (a[j] <= a[j + 1]) {
                check++;
            }
        }
        
        if (check == k - 1) {
            ans++;
        }
    }
    
    cout << ans;
    return 0;
}