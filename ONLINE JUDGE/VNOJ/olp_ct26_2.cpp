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

int m, n, k;
vector<int> a[MAXN];

signed main() {
    fastIO;
    cin >> m >> n >> k;

    for (int i = 1; i <= k; i++) {
        int x, y;
        cin >> x >> y;
        a[x].push_back(y);
    }

    for (int i = 1; i <= m; i++)
        sort(a[i].begin(), a[i].end());

    int d = 0, c = 0, cnt = 0;
    string s;

    while (d < m || c < n) {
        int t = a[d + 1].end() - upper_bound(a[d + 1].begin(), a[d + 1].end(), c);

        if (d < m && cnt + t <= (k + 1) / 2) {
            cnt += t;
            d++;
            s += 'D';
        }
        else {
            c++;
            s += 'R';
        }
    }

    cout << s;

    return 0;
}

/*
- Gọi U là số ô dịch vụ ở phần trên-phải của đường, cần k / 2 <= U <= (k + 1) / 2.
- Đang ở đỉnh (d, c), cnt là U nhỏ nhất có thể (phần còn lại đi sang phải hết rồi mới xuống): đi R thì cnt không đổi, đi D thì cnt tăng thêm t = số ô dịch vụ ở hàng d + 1, cột > c.
- Dời đường 1 ô thì U đổi tối đa 1 nên U đạt mọi giá trị từ cnt đến U lớn nhất, mà đi D không làm giảm U lớn nhất => tham lam: đi D nếu cnt + t <= (k + 1) / 2, ngược lại đi R.
- Độ phức tạp O((k + m + n) log k).
*/
