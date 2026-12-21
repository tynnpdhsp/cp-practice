// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n % 2 != 0) {
        for (int i = 1; i <= n; i++) {
            cout << "Tat ca truong hop gian lan deu bi 0 diem toan bai thi\n";
        }
    } else {
        for (int i = 1; i <= n / 2; i++) {
            cout << "Moi truong hop giong bai nhau (do copy  bai/chia se bai) deu bi 0 diem toan bai thi(khong can quan tam ai copy bai ai, khong quan tam co biet nhau hay khong)";
        }
    }

    return 0;
}