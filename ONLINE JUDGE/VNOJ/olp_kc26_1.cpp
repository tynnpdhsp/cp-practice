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
const int INF = 1e18;

int n, k;
int a[MAXN], pre[MAXN], dp[MAXN];
string s;

bool check(int x) {
    deque<int> dq;
    int lo = 0, last = 0, j = 0;

    for (int i = 1; i <= n; i++) {
        if (s[i - 1] == '1')
            last = i;

        while (pre[i] - pre[lo] > x)
            lo++;

        for (; j < last; j++) {
            while (!dq.empty() && dp[dq.back()] >= dp[j])
                dq.pop_back();
            dq.push_back(j);
        }

        while (!dq.empty() && dq.front() < lo)
            dq.pop_front();

        dp[i] = dq.empty() ? INF : dp[dq.front()] + 1;
    }

    return dp[n] <= k;
}

signed main() {
    fastIO;
    cin >> n >> k;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];
    }

    cin >> s;

    int l = *max_element(a + 1, a + n + 1), r = pre[n];
    while (l < r) {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l;

    return 0;
}

/*
- Binary search đáp án x: kiểm tra có chia được thành <= k thư mục, mỗi thư mục có tổng <= x và có ít nhất 1 ảnh được đánh dấu không.
- dp[i] = số thư mục ít nhất để chia i ảnh đầu, dp[i] = min(dp[j]) + 1 với lo <= j <= last - 1: lo là j nhỏ nhất có pre[i] - pre[j] <= x, last là vị trí ảnh được đánh dấu cuối cùng <= i.
- lo và last đều tăng dần theo i nên lấy min trên đoạn [lo, last - 1] bằng deque (sliding window).
- Độ phức tạp O(n log(tổng a)).
*/
