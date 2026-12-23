// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long tonggt = 0;
    int mahhmax = 0;
    long long hhmax = 0;
    
    long long x, y, z;

    for (int i = 0; i < n; i++) {
        cin >> x >> y >> z;

        if (y != 0) {
            long long tt = y * z;
            tonggt += tt;
            cout << "(" << x << ", " << y << ", " << z << ", " << tt << ")\n";
        }

        if (hhmax < y) {
            hhmax = y;
            mahhmax = x;
        }
    }

    cout << "Tong gia tri tai san: " << tonggt << "\n";
    cout << "Mat hang co so luong lon nhat: " << mahhmax;
    return 0;
}