// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
#include <cmath>
using namespace std;

bool chinhPhuong(int n) {
    int k = sqrt(n);
    return k * k == n;
}

int tongChuSo(int n) {
    int sum = 0;
    
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
        
    return sum; 
}

int main() {
    int n, sum = 0;
    cin >> n;
    
    int a[n];
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    for (int i = 0; i < n; i++) {
        if (chinhPhuong(a[i])) {
            sum += tongChuSo(a[i]);
        }
    }

    cout << sum;
    return 0;
}