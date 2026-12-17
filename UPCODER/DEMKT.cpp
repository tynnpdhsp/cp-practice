// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int cnt[150] = {};
    char c;
    
    while (cin >> c) 
        cnt[c]++;
    
    for (int i = 0; i < 150; i++)
        if (cnt[i] > 0) 
            cout << (char) i << ":" << cnt[i] << endl;
    
    return 0;
}