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

const int MAXN = 2e5 + 5;
const int MOD = 1e9 + 7;

int n, ans;
int a[MAXN], cnt[MAXN];
unsigned long long s[MAXN], h[MAXN];
mt19937_64 rng(time(0));

signed main() {
    fastIO;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
    }

    for (int i = 1; i <= n; i++) {
        int v = a[i];
        unsigned long long x;

        if (--cnt[v]) {
            x = rng();
            s[v] += x;
        }
        else
            x = -s[v];

        h[i] = h[i - 1] + x;
    }

    sort(h, h + n + 1);
    for (int i = 0, j = 0; i <= n; i = j) {
        while (j <= n && h[j] == h[i])
            j++;
        ans += (j - i) * (j - i - 1) / 2;
    }

    cout << ans;

    return 0;
}

/*
- Gán cho mỗi hồ sơ một số ngẫu nhiên 64 bit sao cho tổng các hồ sơ cùng mã bằng 0 (mod 2^64): các lần xuất hiện trước nhận số ngẫu nhiên, lần cuối nhận số đối của tổng các lần trước.
- Gọi h[i] là tổng các số của i hồ sơ đầu: mã nào có đủ hồ sơ trong đoạn thì đóng góp 0, mã nào thiếu thì đóng góp một số ngẫu nhiên khác 0, nên [l, r] trọn bộ <=> h[r] = h[l - 1] (sai với xác suất không đáng kể).
- Đếm số cặp bằng nhau trong h[0..n]: sort rồi cộng c * (c - 1) / 2 cho mỗi nhóm c giá trị bằng nhau.
- Độ phức tạp O(n log n).
*/
