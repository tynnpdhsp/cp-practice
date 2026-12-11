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
const int MAXA = 1e6 + 5;
const int MOD = 1e9 + 7;

int n, T, S;
int a[MAXN], val[MAXN], spf[MAXA];
vector<pair<int, int>> pr[MAXA];

signed main() {
    fastIO;
    cin >> n;

    for (int i = 2; i < MAXA; i++)
        if (!spf[i])
            for (int j = i; j < MAXA; j += i)
                if (!spf[j])
                    spf[j] = i;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        val[i] = 1;

        int x = a[i];
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) {
                x /= p;
                e++;
            }
            pr[p].push_back({i, e});
        }
    }

    for (int p = 2; p < MAXA; p++) {
        if (pr[p].empty())
            continue;

        int c = pr[p].size(), mx = 0;
        vector<int> e;
        for (auto [i, k] : pr[p]) {
            e.push_back(k);
            mx = max(mx, k);
        }

        for (int th = 1; th <= mx; th++) {
            int t = 0, k = 0;
            for (int j = c - 1; j >= 0; j--) {
                if (pr[p][j].second < th)
                    continue;

                k++;
                int pos = pr[p][j].first, d = n - k + 1 - pos;
                if (d > 0)
                    t = max(t + 1, d + (pos % 2 == 0));
            }
            T = max(T, t);
        }

        sort(e.begin(), e.end());
        for (int j = 0; j < c; j++)
            for (int k = 0; k < e[j]; k++)
                val[n - c + 1 + j] = val[n - c + 1 + j] * p % MOD;
    }

    for (int i = 1; i <= n; i++)
        S = (S + val[i]) % MOD;

    cout << T << " " << S;

    return 0;
}

/*
- Xét riêng từng số nguyên tố p: số mũ của p trong gcd là min, trong lcm là max, nên mỗi lần ghép cặp thì cặp số mũ (x, y) thành (min, max), tức là đổi chỗ nếu số trái lớn hơn, giống một bước của bubble sort.
- a[i] là ước của a[i + 1] <=> mọi số mũ ở vị trí i <= số mũ ở vị trí i + 1, nên hệ thống đồng bộ <=> dãy số mũ của mọi p đều tăng dần, và dãy cuối của mỗi p chính là các số mũ ban đầu sort tăng dần (số mũ khác 0 dồn về cuối), nhân vào val[] rồi cộng lại được S.
- Tính T: với mỗi ngưỡng th, ghi 1 ở các vị trí có số mũ >= th, còn lại ghi 0; một bước đổi chỗ trên số mũ cũng là một bước đổi chỗ trên dãy 0/1 này, và dãy số mũ đã tăng dần <=> mọi dãy 0/1 đều có dạng 0..01..1, nên T = max theo p và th của số vòng để dãy 0/1 dồn hết số 1 về cuối.
- Trên dãy 0/1, mỗi vòng số 1 nào nằm ở ô trái của một cặp được ghép và ô phải là 0 thì bước sang phải 1 ô (vòng lẻ ghép (1, 2), (3, 4), ... nên ở vòng 1 chỉ số 1 ở vị trí lẻ đi được).
- Xét các số 1 từ phải sang, số 1 thứ k ở vị trí pos phải tới n - k + 1, cách d = n - k + 1 - pos bước: không bị chặn thì nó cần d vòng (thêm 1 vòng chờ nếu pos chẵn), bị số 1 bên phải chặn thì tới sau số đó đúng 1 vòng, nên khi d > 0 thì t = max(t + 1, d + (pos chẵn ? 1 : 0)).
- Độ phức tạp O(A log log A + n log A) với A = 10^6.
*/
