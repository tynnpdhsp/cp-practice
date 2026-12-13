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

int tc, l, a, b;

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> l >> a >> b;
        int x = __gcd(a, l), y = __gcd(b, l);
        cout << l / (x / __gcd(x, y) * y) << "\n";
    }

    return 0;
}

/*
- Đi bước a trên vòng l ô thì thăm đúng các bội của gcd(a, l), tương tự bước b thăm các bội của gcd(b, l).
- Ô có cả 2 loại là bội chung, tức bội của lcm(gcd(a, l), gcd(b, l)) (là ước của l), nên đáp án là l / lcm; độ phức tạp O(log) mỗi test.
*/
