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

int tc, n, m, p;
int x[MAXN], id[MAXN], dsu[MAXN], sz[MAXN], top[MAXN], eu[MAXN], ev[MAXN];
int par[MAXN], ch[MAXN][2], cnt[MAXN], mx1[MAXN], mx2[MAXN], mn[MAXN], low[MAXN], lab[MAXN];

int find(int u) {
    while (dsu[u] != u) {
        dsu[u] = dsu[dsu[u]];
        u = dsu[u];
    }
    return u;
}

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> n >> m >> p;
        for (int i = 1; i <= n; i++) {
            id[i] = 0;
            dsu[i] = top[i] = i;
            sz[i] = 1;
        }

        for (int i = 1; i <= p; i++) {
            cin >> x[i];
            id[x[i]] = i;
        }

        for (int i = 0; i < m; i++) {
            int u, v, c;
            cin >> u >> v >> c;
            eu[c] = u;
            ev[c] = v;
        }

        int k = n;
        for (int c = 1; c <= m; c++) {
            int a = find(eu[c]), b = find(ev[c]);
            if (a == b)
                continue;

            if (sz[a] < sz[b])
                swap(a, b);
            dsu[b] = a;
            sz[a] += sz[b];

            k++;
            ch[k][0] = top[a];
            ch[k][1] = top[b];
            par[top[a]] = par[top[b]] = k;
            top[a] = k;
        }
        par[k] = 0;

        for (int v = 1; v <= k; v++) {
            if (v <= n) {
                cnt[v] = id[v] > 0;
                mx1[v] = id[v];
                mx2[v] = 0;
                mn[v] = id[v] ? id[v] : INF;
                continue;
            }

            int a = ch[v][0], b = ch[v][1];
            cnt[v] = cnt[a] + cnt[b];
            mx1[v] = max(mx1[a], mx1[b]);
            mx2[v] = max(min(mx1[a], mx1[b]), max(mx2[a], mx2[b]));
            mn[v] = min(mn[a], mn[b]);
        }

        int T = n + 1;
        while (cnt[T] < p)
            T++;

        for (int v = k; v >= 1; v--) {
            low[v] = cnt[v] >= 2 ? v : low[par[v]];
            lab[v] = v == ch[T][0] ? 0 : v == ch[T][1] ? 1 : lab[par[v]];
        }

        for (int i = 1; i <= p; i++)
            cout << mn[ch[T][!lab[x[i]]]] << " \n"[i == p];

        for (int i = 1; i <= p; i++) {
            int A = low[x[i]];
            cout << (mx1[A] != i ? mx1[A] : mx2[A]) << " \n"[i == p];
        }
    }

    return 0;
}

/*
- Mọi chi phí khác nhau (là hoán vị 1..m nên xếp cạnh bằng mảng theo chi phí), dựng cây khi chạy Kruskal: mỗi lần nối 2 thành phần thì tạo nút mới làm cha của 2 gốc với trọng số bằng cạnh đó; D(a, b) chính là trọng số LCA của a và b, đi lên thì trọng số tăng.
- MAXMIN: T là nút thấp nhất chứa đủ p nút đặc biệt, 2 con của T đều có nút đặc biệt; x_i ở bên này thì D lớn nhất = w(T), đạt tại mọi nút đặc biệt bên kia, nên đáp án là chỉ số nhỏ nhất bên kia.
- MINMAX: A là tổ tiên thấp nhất của x_i có >= 2 nút đặc biệt, D nhỏ nhất = w(A), đạt tại mọi nút đặc biệt khác trong cây con A, nên đáp án là chỉ số lớn nhất trong cây con A khác i (mỗi nút giữ 2 chỉ số lớn nhất).
- Nút cha luôn tạo sau nút con nên duyệt id tăng dần để tính từ dưới lên (số nút đặc biệt, min, 2 max), giảm dần để truyền từ trên xuống (A thấp nhất, x_i ở bên nào của T); độ phức tạp O((n + m) α(n)).
*/
