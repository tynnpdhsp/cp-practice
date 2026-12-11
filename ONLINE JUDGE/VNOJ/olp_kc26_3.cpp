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

const int MAXN = 1e3 + 5;
const int MOD = 1e9 + 7;

int n, m, k, ans = -1;
string g[MAXN];
bool a[205][MAXN];
int prv[205][MAXN], cnt[MAXN], row[MAXN], P[MAXN];

signed main() {
    fastIO;
    cin >> n >> m >> k;

    for (int i = 0; i < n; i++)
        cin >> g[i];

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (n <= m)
                a[i][j] = g[i - 1][j - 1] == '1';
            else
                a[j][i] = g[i - 1][j - 1] == '1';
        }

    if (n > m)
        swap(n, m);

    for (int i = 1; i <= n; i++) {
        int last = 0;
        for (int j = 1; j <= m; j++) {
            prv[i][j] = last;
            if (a[i][j])
                last = j;
        }
    }

    for (int u = 1; u <= n; u++) {
        for (int j = 1; j <= m; j++)
            cnt[j] = 0;

        for (int v = u; v <= n; v++) {
            for (int j = 1; j <= m; j++)
                if (a[v][j]) {
                    cnt[j]++;
                    row[j] = v;
                }

            int lo = 1, p = 0;
            for (int r = 1; r <= m; r++) {
                P[r] = P[r - 1] + cnt[r];

                if (cnt[r] >= 2)
                    lo = r + 1;
                else if (cnt[r] == 1)
                    lo = max(lo, prv[row[r]][r] + 1);

                while (P[p] < P[r] - k)
                    p++;

                int j = max(p, lo - 1);
                if (j < r && P[j] == P[r] - k)
                    ans = max(ans, (v - u + 1) * (r - j));
            }
        }
    }

    cout << ans;

    return 0;
}

/*
- Nếu n > m thì đổi vai trò hàng và cột để n <= 200, duyệt mọi cặp hàng (u, v) và giữ cnt[c] = số quân xe của cột c trong các hàng u..v.
- Với mỗi cột r, lo là l nhỏ nhất để [l, r] không có cột hay hàng nào chứa >= 2 quân: cột r có >= 2 quân thì lo = r + 1, có đúng 1 quân ở hàng i thì lo >= (cột của quân xe trước đó trên hàng i) + 1.
- Cần P[r] - P[l - 1] = k với P là prefix sum của cnt, P không giảm nên dùng two pointers tìm l - 1 nhỏ nhất >= lo - 1 có P[l - 1] = P[r] - k.
- Độ phức tạp O(n^2 * m).
*/
