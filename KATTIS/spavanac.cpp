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

int h, m;

signed main() {
    fastIO;
    cin >> h >> m;

    int t = (h * 60 + m - 45 + 1440) % 1440;
    cout << t / 60 << " " << t % 60 << "\n";

    return 0;
}

/*
- Đổi ra phút rồi trừ 45, cộng 1440 (số phút một ngày) rồi mod 1440 để quay vòng qua nửa đêm.
*/
