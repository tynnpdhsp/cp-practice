// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;
 
int main() {
    int n = 0;
    char a[100];
    
    while (cin >> a[n]) {
        n += 1;
    }
    
    int dem = 1;

    for (int i = 1; i < n; i++) {
        if (a[i - 1] != a[i]) {
            cout << dem << a[i - 1];
            dem = 1;
        } else {
            dem += 1;
        }
    }

    cout << dem << a[n - 1];
    return 0;
}