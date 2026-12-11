// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define endl '\n'
#define int long long
#define inp freopen("file.inp", "r", stdin)
#define out freopen("file.out", "w", stdout)
#define TIME 1.0*clock()/CLOCKS_PER_SEC
#define fastIO ios_base::sync_with_stdio(0); cin.tie(0)
#define indexed_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>

const int MAXN = 55;
const int MOD = 1e9 + 7;

int tc, n, h, y[11];

int L(int i) {
    return y[i] < 0 ? 0 : y[i];
}

int R(int i) {
    return y[i] < 0 ? n : y[i];
}

bool ok(int i, int v) {
    return v >= 0 && (y[i] < 0 || y[i] == v);
}

void fix(int &lo, int &hi, int i, int v) {
    if (y[i] >= 0) {
        lo = max(lo, v);
        hi = min(hi, v);
    }
}

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> n;
        for (int i = 1; i <= 10; i++)
            cin >> y[i];

        int ans = 0;
        h = n / 2;
        if (n % 2 == 0)
            for (int x3 = L(3); x3 <= R(3); x3++)
                for (int x4 = L(4); x4 <= R(4); x4++)
                    for (int x6 = L(6); x6 <= R(6); x6++)
                        for (int x7 = L(7); x7 <= R(7); x7++) {
                            if (!ok(2, h - x3 + x7 - x6) || !ok(5, h - x7 + x6 - x4))
                                continue;

                            int lo = max(0LL, x3 + x4 - h), hi = min(h - x6 + x4, h - x7 + x3);
                            fix(lo, hi, 8, y[8]);
                            fix(lo, hi, 1, y[1] - h + x3 + x4);
                            fix(lo, hi, 9, h - x6 + x4 - y[9]);
                            fix(lo, hi, 10, h - x7 + x3 - y[10]);
                            ans += max(0LL, hi - lo + 1);
                        }

        cout << ans << "\n";
    }

    return 0;
}

/*
- Mỗi ô nằm trên đúng 2 đường nên cộng cả 5 đường được 2 * (x1 + ... + x10) = 5n, n lẻ thì đáp án là 0.
- Với n chẵn, h = n / 2: biết 5 ô bên trong x3, x4, x6, x7, x8 thì 5 đỉnh nhọn xác định duy nhất: x1 = h - x3 - x4 + x8, x9 = h - x6 + x4 - x8, x10 = h - x7 + x3 - x8, x2 = h - x3 + x7 - x6, x5 = h - x7 + x6 - x4 (thay lại thì cả 5 đường đều bằng n).
- Duyệt x3, x4, x6, x7 (ô đã cố định thì chỉ lấy giá trị đó); x2, x5 không phụ thuộc x8 nên kiểm tra ngay, còn x1, x9, x10 >= 0 và các ô cố định cho một đoạn [lo, hi] của x8, cộng hi - lo + 1 vào đáp án.
- Mọi ô >= 0 thì mỗi ô tự <= n vì cùng đường với 3 ô không âm khác, nên không cần chặn trên; độ phức tạp O(n^4) mỗi test.
*/
