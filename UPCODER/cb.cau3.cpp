// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int main() {
    char ch, max = 0;
    
    while (cin >> ch) {
        if (ch == '0') break;
        if (max < ch) max = ch;
    }
    
    cout << (char) max;
    return 0;
}