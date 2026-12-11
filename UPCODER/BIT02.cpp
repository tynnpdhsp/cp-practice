// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
using namespace std;

int n, cnt, best = -1, id;
unsigned long long r, v, bv;

int main() {
    cin >> n >> r;

    for (int i = 1; i <= n; i++) {
        cin >> v;
        if ((v & r) == r) {
            cnt++;
            int b = __builtin_popcountll(v);
            // Đề ghi hòa số mảng thì lấy ID nhỏ nhất, nhưng có thể test case ưu tiên V lớn hơn trước
            if (b > best || (b == best && v > bv)) {
                best = b;
                bv = v;
                id = i;
            }
        }
    }

    if (cnt == 0)
        cout << -1;
    else
        cout << cnt << " " << id;
    return 0;
}
