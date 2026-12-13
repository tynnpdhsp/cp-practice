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

int tc, n, m;
int b[MAXN], pre[MAXN];

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> n >> m;
        for (int i = 0; i < n; i++) {
            cin >> b[i];
            b[i] %= m;
        }

        sort(b, b + n);
        for (int i = 0; i < n; i++)
            b[i + n] = b[i] + m;
        for (int i = 0; i < 2 * n; i++)
            pre[i + 1] = pre[i] + b[i];

        int ans = INF;
        for (int s = 0; s < n; s++) {
            int k = s + n / 2;
            int res = b[k] * (k - s) - (pre[k] - pre[s]) + (pre[s + n] - pre[k + 1]) - b[k] * (s + n - 1 - k);
            ans = min(ans, res);
        }

        cout << ans << "\n";
    }

    return 0;
}

/*
- Chỉ cần a_i mod M, chi phí của mỗi phần tử là khoảng cách trên vòng tròn độ dài M từ a_i mod M tới x mod M.
- Sort các phần dư rồi nhân đôi (thêm b_i + M), mỗi đoạn N phần tử liên tiếp là một cách cắt vòng thành đường thẳng; trên đường thẳng chọn x là median của đoạn, chi phí tính bằng prefix sum.
- Chi phí trên đường thẳng luôn >= trên vòng, còn đoạn gồm các điểm cách x tối ưu không quá M/2 thì cho đúng giá trị tối ưu, nên đáp án là min qua N đoạn; độ phức tạp O(N log N) mỗi test.
*/
