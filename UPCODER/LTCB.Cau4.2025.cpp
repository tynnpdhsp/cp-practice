// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

struct HangHoa {
    int maSo;
    long long soLuong;
    long long donGia;
};

int main() {
    int n;
    cin >> n;

    HangHoa a[n];
    long long tonggt = 0;
    int mahhmax = 0;
    long long hhmax = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i].maSo >> a[i].soLuong >> a[i].donGia;

        if (a[i].soLuong != 0) {
            long long tt = a[i].soLuong * a[i].donGia;
            tonggt += tt;
            cout << "(" << a[i].maSo << ", " << a[i].soLuong << ", " << a[i].donGia << ", " << tt << ")\n";
        }

        if (hhmax < a[i].soLuong) {
            hhmax = a[i].soLuong;
            mahhmax = a[i].maSo;
        }
    }

    cout << "Tong gia tri tai san: " << tonggt << "\n";
    cout << "Mat hang co so luong lon nhat: " << mahhmax;
    return 0;
}