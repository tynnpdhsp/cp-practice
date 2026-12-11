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

const int MAXN = 5e5 + 5;
const int MAXM = 1.5e6 + 5;
const int MOD = 1e9 + 7;

int T, n, m, ans;
int eu[MAXM], ev[MAXM], adj[MAXM];
int st[MAXN], ord[MAXN], tim[MAXN], dsu[MAXN], sz[MAXN], stk[MAXN], pw[MAXN];
int parA[MAXN], tinA[MAXN], toutA[MAXN], idA[MAXN], csA[MAXN], chA[MAXN], heavy[MAXN];
int parB[MAXN], tinB[MAXN], toutB[MAXN], idB[MAXN], csB[MAXN], chB[MAXN];
int H[MAXN], acc[MAXN], cnt[MAXN], bit[MAXN], es[MAXN], el[2 * MAXN];

int findSet(int x) {
    int r = x;
    while (dsu[r] != r)
        r = dsu[r];

    while (dsu[x] != r) {
        int y = dsu[x];
        dsu[x] = r;
        x = y;
    }

    return r;
}

int build(int par[]) {
    cin >> m;
    for (int i = 0; i < m; i++)
        cin >> eu[i] >> ev[i];

    for (int i = 1; i <= n; i++) {
        cin >> ord[i];
        tim[ord[i]] = i;
    }

    for (int v = 1; v <= n + 1; v++)
        st[v] = 0;

    for (int i = 0; i < m; i++) {
        if (tim[eu[i]] > tim[ev[i]])
            swap(eu[i], ev[i]);
        st[eu[i] + 1]++;
    }

    for (int v = 1; v <= n; v++)
        st[v + 1] += st[v];

    for (int v = 1; v <= n; v++)
        sz[v] = st[v];

    for (int i = 0; i < m; i++)
        adj[sz[eu[i]]++] = ev[i];

    for (int i = n; i >= 1; i--) {
        int v = ord[i];
        dsu[v] = v;
        par[v] = 0;

        for (int j = st[v]; j < st[v + 1]; j++) {
            int r = findSet(adj[j]);
            if (r != v) {
                par[r] = v;
                dsu[r] = v;
            }
        }
    }

    return ord[1];
}

void euler(int root, int par[], int cs[], int ch[], int tin[], int tout[], int id[]) {
    for (int v = 1; v <= n + 1; v++)
        cs[v] = 0;

    for (int v = 1; v <= n; v++)
        if (par[v])
            cs[par[v] + 1]++;

    for (int v = 1; v <= n; v++)
        cs[v + 1] += cs[v];

    for (int v = 1; v <= n; v++)
        sz[v] = cs[v];

    for (int v = 1; v <= n; v++)
        if (par[v])
            ch[sz[par[v]]++] = v;

    int top = 0, timer = 0;
    stk[top++] = root;
    while (top) {
        int v = stk[--top];
        tin[v] = ++timer;
        id[timer] = v;
        for (int j = cs[v + 1] - 1; j >= cs[v]; j--)
            stk[top++] = ch[j];
    }

    for (int v = 1; v <= n; v++)
        sz[v] = 1;

    for (int i = n; i >= 2; i--)
        sz[par[id[i]]] += sz[id[i]];

    for (int v = 1; v <= n; v++)
        tout[v] = tin[v] + sz[v] - 1;
}

void update(int x) {
    for (; x <= n; x += x & -x)
        bit[x]++;
}

int get(int x) {
    int res = 0;
    for (; x > 0; x -= x & -x)
        res += bit[x];
    return res;
}

void add(int x) {
    ans = ((ans + x) % MOD + MOD) % MOD;
}

signed main() {
    fastIO;

    pw[0] = 1;
    for (int i = 1; i < MAXN; i++)
        pw[i] = pw[i - 1] * 2 % MOD;

    cin >> T;
    while (T--) {
        cin >> n;

        int rootA = build(parA);
        euler(rootA, parA, csA, chA, tinA, toutA, idA);
        for (int v = 1; v <= n; v++) {
            heavy[v] = 0;
            for (int j = csA[v]; j < csA[v + 1]; j++)
                if (!heavy[v] || sz[chA[j]] > sz[heavy[v]])
                    heavy[v] = chA[j];
        }

        int rootB = build(parB);
        euler(rootB, parB, csB, chB, tinB, toutB, idB);

        for (int v = 0; v <= n + 1; v++)
            es[v] = 0;

        for (int v = 1; v <= n; v++) {
            H[v] = acc[v] = cnt[v] = bit[v] = 0;
            int h = heavy[parB[v]];
            if (parB[v] && h) {
                es[toutA[h] + 1]++;
                es[tinA[h]]++;
            }
        }

        for (int p = 0; p <= n; p++)
            es[p + 1] += es[p];

        for (int p = 0; p <= n; p++)
            sz[p] = es[p];

        for (int v = 1; v <= n; v++) {
            int h = heavy[parB[v]];
            if (parB[v] && h) {
                el[sz[toutA[h]]++] = 2 * v + 1;
                el[sz[tinA[h] - 1]++] = 2 * v;
            }
        }

        for (int p = 0; p <= n; p++) {
            if (p >= 1)
                update(tinB[idA[p]]);

            for (int k = es[p]; k < es[p + 1]; k++) {
                int v = el[k] / 2, val = get(toutB[v]) - get(tinB[v] - 1);
                H[v] += el[k] % 2 ? val : -val;
            }
        }

        ans = 0;
        for (int w = 1; w <= n; w++) {
            int X = 1;

            for (int j = csA[w]; j < csA[w + 1]; j++) {
                int c = chA[j];
                if (c == heavy[w])
                    continue;

                int q = 0, top = 0;
                for (int i = tinA[c]; i <= toutA[c]; i++) {
                    int x = idA[i];
                    if (tinB[x] <= tinB[w] || tinB[x] > toutB[w])
                        continue;

                    q++;
                    int lo = csB[w], hi = csB[w + 1] - 1;
                    while (lo < hi) {
                        int mid = (lo + hi + 1) / 2;
                        if (tinB[chB[mid]] <= tinB[x])
                            lo = mid;
                        else
                            hi = mid - 1;
                    }

                    int d = chB[lo];
                    if (!cnt[d])
                        stk[top++] = d;
                    cnt[d]++;
                }

                for (int i = 0; i < top; i++) {
                    int d = stk[i];
                    add(pw[cnt[d]] - 1);
                    acc[d] += cnt[d];
                    cnt[d] = 0;
                }

                X += q;
                add(1 - pw[q]);
            }

            if (heavy[w]) {
                int q = 0;
                for (int j = csB[w]; j < csB[w + 1]; j++) {
                    int d = chB[j];
                    q += H[d];
                    add(pw[H[d]] - 1);
                }

                X += q;
                add(1 - pw[q]);
            }

            for (int j = csB[w]; j < csB[w + 1]; j++) {
                int d = chB[j];
                add(1 - pw[H[d] + acc[d]]);
            }

            add(pw[X] - 1);
        }

        cout << ans << endl;
    }

    return 0;
}

/*
- Duyệt ngược thứ tự tắt và nối các thành phần bằng DSU: khi bật lại v, gốc của các thành phần kề v nhận cha là v, được cây A (tương tự cây B), cây con của v là thành phần chứa v ngay trước khi tắt v.
- Số hiệu ghi được của nhóm S chính là LCA của S trên cây (tắt LCA thì S mất một trạm hoặc bị tách ra, tắt các trạm khác trước đó thì S vẫn liên lạc qua cây con của LCA), nên cần đếm S có LCA trên A = LCA trên B.
- Với mỗi w, đặt X = subA(w) ∩ subB(w): S có LCA = w ở cả hai cây <=> S ⊆ X và S không nằm gọn trong cây con của một con nào của w trên A, cũng như trên B; bao hàm - loại trừ: (2^|X| - 1) - tổng theo con c trên A (2^|subA(c) ∩ subB(w)| - 1) - tổng theo con d trên B (2^|subA(w) ∩ subB(d)| - 1) + tổng theo cặp (c, d) (2^|subA(c) ∩ subB(d)| - 1).
- Con c trên A không phải con có cây con lớn nhất thì duyệt hết các đỉnh trong cây con của c, tìm con d trên B chứa đỉnh đó bằng binary search trên tin (mỗi đỉnh chỉ bị duyệt O(log n) lần), còn với con lớn nhất h thì H[d] = |subA(h) ∩ subB(d)| được đếm offline bằng BIT theo thứ tự tin trên A; mọi kích thước giao khác đều cộng ra từ hai phần này.
- Độ phức tạp O((N + M) α(N) + N log^2 N).
*/
