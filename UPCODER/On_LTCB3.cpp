// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;
 
int main() {
    int a, b, c; 
    cin >> a >> b >> c;
    
    int max = a; 
    
    if( max < b) {
        max = b;
    }
    
    if (max < c) {
        max = c;
    }

    int max2 = -999;
    
    if (max2 < a && a < max) {
        max2 = a;
    }
    
    if (max2 < b && b < max) {
        max2 = b;
    }
    
    if (max2 < c && c < max) {
        max2 = c;
    }

    cout << max2;
    
    if (max2 % 2 == 0) {
        cout << " la so chan";
    } else {
        cout << " la so le";
    }

    return 0;
}