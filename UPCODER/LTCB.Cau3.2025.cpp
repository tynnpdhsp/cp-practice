// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int a, b;
    
    cin >> a;

    int len = 1;
    int kq = 1;

    for (int i = 1; i < n; i++) {
        cin >> b;
        
        if (a < b) 
            len++;
        else 
            len = 1;

        a = b;
        kq = max(kq, len);
    }

    cout << kq;
    return 0;
}