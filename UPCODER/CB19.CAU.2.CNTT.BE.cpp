// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    if (a > b) {
        for (int i = 1; i <= a; i++) {
            cout << "Em xin hua khong gian lan\n";
        }
    }
            
    if (a < b) {
        for (int i = 1; i <= b; i++) {
            cout << "Neu gian lan se bi 0 diem toan bai thi\n";
        }
    }
            
    if (a == b) {
        for (int i = 1; i <= a + b; i++) {
            cout << "Em se co gang hoc tap tot\n";
        }
    }
        
    return 0;
}