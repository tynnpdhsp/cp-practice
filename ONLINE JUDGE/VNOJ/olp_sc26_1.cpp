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

const int MAXA = 1e6 + 5;
const int MOD = 1e9 + 7;

int n, k, cnt, T, ans;
int spf[MAXA], last[MAXA], L[MAXA], W[MAXA][7];
int p[7], e[7], d[245], has[245], full[245];

signed main() {
    fastIO;
    cin >> n;

    for (int i = 2; i < MAXA; i++)
        if (!spf[i])
            for (int j = i; j < MAXA; j += i)
                if (!spf[j])
                    spf[j] = i;

    for (int x = 1; x <= n; x++) {
        int a;
        cin >> a;

        k = 0;
        for (int y = a; y > 1; k++) {
            p[k] = spf[y];
            e[k] = 0;
            while (y % p[k] == 0) {
                y /= p[k];
                e[k]++;
            }
        }

        cnt = 1;
        d[0] = 1;
        has[0] = full[0] = 0;
        for (int t = 0; t < k; t++) {
            int sz = cnt;
            for (int i = 0; i < sz; i++) {
                int v = d[i];
                for (int c = 1; c <= e[t]; c++) {
                    v *= p[t];
                    d[cnt] = v;
                    has[cnt] = has[i] | (1 << t);
                    full[cnt] = full[i] | (c == e[t] ? 1 << t : 0);
                    cnt++;
                }
            }
        }

        for (int i = 0; i < cnt; i++) {
            int g = d[i], cur = x, r = 0;
            for (int t = 0; t < k; t++) {
                if (!(full[i] >> t & 1)) {
                    int N = g * p[t];
                    int z = last[g] > last[N] ? last[g] : W[N][r];
                    W[N][r] = z;
                    cur = min(cur, z);
                }
                if (has[i] >> t & 1)
                    r++;
            }

            T += cur - L[g];
            L[g] = cur;
        }

        for (int i = 0; i < cnt; i++)
            last[d[i]] = x;

        ans += T;
    }

    cout << ans;

    return 0;
}

/*
- g là gcd của một tập con trong [l, r] <=> gcd của mọi a[i] chia hết cho g trong [l, r] bằng g (lấy hết các số chia hết cho g là tốt nhất).
- Cố định r thì g đạt được <=> l <= L[g], L[g] chỉ đổi khi gặp số chia hết cho g, nên đáp án = tổng theo r của T = tổng mọi L[g], tại vị trí x chỉ cập nhật L[g] với g là ước của a[x].
- Với g là ước của a[x]: gcd các số chia hết cho g trong [l, x] bằng g <=> với mọi số nguyên tố q chia hết a[x] / g, đoạn có một số chia hết cho g nhưng không chia hết cho g * q, nên L[g] = min theo q của z = vị trí cuối cùng < x như vậy (g = a[x] thì L[g] = x).
- Tính z: nếu số chia hết cho g cuối cùng trước x không chia hết cho g * q (last[g] > last[g * q]) thì z = last[g], ngược lại z bằng giá trị đã tính ở lần gặp số chia hết cho g * q trước đó, lưu ở W[g * q][r] với r là thứ tự của q trong các ước nguyên tố của g * q.
- Độ phức tạp O(A log log A + tổng theo i của số ước của a[i] * số ước nguyên tố của a[i]) với A = 10^6.
*/
