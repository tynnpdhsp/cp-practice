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

const int MAXN = 1e6 + 5;
const int MOD = 1e9 + 7;
const int INF = 1e18;

int n, k, tot, ans;
string s;
int pre[205];
bool dp[105][105][35];

signed main() {
    fastIO;
    cin >> n >> k >> s;

    s += s;
    for (int i = 0; i < 2 * n; i++)
        pre[i + 1] = pre[i] + (s[i] == 'B');
    tot = pre[n];

    for (int len = 1; len <= n; len++)
        for (int i = 0; i < n; i++)
            for (int b = 0; b < k; b++) {
                int c = tot - (pre[i + len] - pre[i]) - b;
                if (c < 0 || c >= k)
                    continue;

                int x = b + (s[i] == 'B'), y = b + (s[i + len - 1] == 'B');
                if (x < k && !dp[(i + 1) % n][len - 1][c])
                    dp[i][len][b] = 1;
                if (y < k && !dp[i][len - 1][c])
                    dp[i][len][b] = 1;
            }

    for (int i = 0; i < n; i++)
        ans += dp[i][n][0];
    cout << ans << "\n";

    return 0;
}

/*
- Cắt ở vị trí i thì được chuỗi bắt đầu từ i dài n, sau mỗi lượt phần còn lại luôn là một đoạn liên tiếp trên vòng nên dp trên các đoạn (i, len), nhân đôi xâu để khỏi xử lý vòng.
- Số hạt xanh đã rút của cả 2 người = tot - số B trong đoạn, nên chỉ cần lưu b là số hạt xanh của người đang đi, người kia có c = tot - cnt - b.
- dp[i][len][b] = 1 nếu rút được một đầu mà mình chưa đủ k hạt xanh và đối thủ thua ở đoạn mới (với số hạt xanh c); đáp án đếm các i có dp[i][n][0] = 1, độ phức tạp O(n^2 k).
*/
