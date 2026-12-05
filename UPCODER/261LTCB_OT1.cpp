// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

struct PT {
    string ma;
    int diem;
};

int main() {
    int n, s, k;
    PT a[105];
    cin >> n >> s >> k;

    for (int i = 1; i <= n; i++)
        cin >> a[i].ma >> a[i].diem;

    int pos = (s - 1 + k) % n + 1;
    cout << a[pos].ma << " " << a[pos].diem;
    return 0;
}
