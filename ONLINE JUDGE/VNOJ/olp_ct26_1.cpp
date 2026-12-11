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

int m, n, q;
int cntA[MAXN], cntB[MAXN], f[MAXN];

signed main() {
    fastIO;
    cin >> m >> n >> q;

    for (int i = 1; i <= m; i++) {
        int x;
        cin >> x;
        cntA[x]++;
    }

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        cntB[x]++;
    }

    for (int d = MAXN - 1; d >= 1; d--) {
        int x = 0, y = 0;
        for (int k = d; k < MAXN; k += d) {
            x += cntA[k];
            y += cntB[k];
        }

        f[d] = x * y;
        for (int k = 2 * d; k < MAXN; k += d)
            f[d] -= f[k];
    }

    while (q--) {
        int d;
        cin >> d;
        cout << f[d] << " ";
    }

    return 0;
}

/*
- Phòng a[i] x b[j] dùng gạch cạnh gcd(a[i], b[j]), nên cần đếm số cặp (i, j) có gcd(a[i], b[j]) = d.
- x = cntA[d] + cntA[2d] + ... là số a[i] chia hết cho d, y tương tự với b => x * y là số cặp có gcd chia hết cho d.
- Bỏ đi các cặp có gcd là 2d, 3d, ... thì còn số cặp có gcd đúng bằng d: f[d] = x * y - (f[2d] + f[3d] + ...), nên duyệt d từ lớn về nhỏ.
- Độ phức tạp O(V log V) với V = 1e6.
*/
