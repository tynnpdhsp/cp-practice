// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("popcnt")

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

const int W = 2192;
const int MOD = 1e9 + 7;

int n, q, m, k, top;
int a[49], g[49], rw[7], cl[7], st[49];
int b[49][7][W], one[W], t[64][W];
int *lf[64];

bool put(int i, int j, int v) {
    int c = i * n + j;
    if (a[c])
        return a[c] == v + 1;
    if ((rw[i] | cl[j]) >> v & 1)
        return false;

    a[c] = v + 1;
    rw[i] |= 1 << v;
    cl[j] |= 1 << v;
    st[top++] = c;
    return true;
}

void undo(int to) {
    while (top > to) {
        int c = st[--top], v = a[c] - 1;
        rw[c / n] ^= 1 << v;
        cl[c % n] ^= 1 << v;
        a[c] = 0;
    }
}

void go(int c) {
    while (c < m && a[c])
        c++;

    if (c == m) {
        for (int i = 0; i < m; i++)
            b[i][a[i] - 1][k >> 6] |= 1LL << (k & 63);
        k++;
        return;
    }

    int i = c / n, j = c % n;
    for (int v = 0; v < n; v++) {
        int cur = top;
        if (put(i, j, v) && put(j, v, i) && put(v, i, j))
            go(c + 1);
        undo(cur);
    }
}

int *at(int p) {
    return p < 64 ? t[p] : lf[p - 64];
}

void pull(int p) {
    int *x = at(2 * p), *y = at(2 * p + 1);
    for (int i = 0; i < W; i++)
        t[p][i] = x[i] & y[i];
}

void upd(int c) {
    lf[c] = g[c] ? b[c][g[c] - 1] : one;
    for (int p = (64 + c) / 2; p; p /= 2)
        pull(p);
}

int cnt() {
    int res = 0;
    for (int i = 0; i < W; i++)
        res += __builtin_popcountll(t[1][i]);
    return res;
}

signed main() {
    fastIO;
    cin >> n >> q;
    m = n * n;

    for (int i = 0; i < m; i++)
        cin >> g[i];

    go(0);
    for (int i = 0; i < k; i++)
        one[i >> 6] |= 1LL << (i & 63);

    for (int c = 0; c < 64; c++)
        lf[c] = c < m && g[c] ? b[c][g[c] - 1] : one;
    for (int p = 63; p; p--)
        pull(p);

    cout << cnt() << endl;

    while (q--) {
        int type, i, j, v = 0;
        cin >> type >> i >> j;
        if (type == 1)
            cin >> v;

        int c = (i - 1) * n + j - 1;
        g[c] = v;
        upd(c);
        cout << cnt() << endl;
    }

    return 0;
}

/*
- a(i, j) = v kéo theo a(j, v) = i và a(v, i) = j (áp điều kiện cho ô (j, v)), nên mỗi lần điền 1 ô thì điền luôn cả 3 ô (i, j), (j, v), (v, i).
- Quay lui điền như vậy (kiểm tra trùng hàng/cột bằng bitmask) sinh ra hết các bảng hợp lệ: n = 7 chỉ có 140256 bảng, nên mỗi tập bảng là một bitset W = 2192 số 64 bit.
- b[c][v] = bitset các bảng có ô c bằng v; đáp án = popcount của AND các b[c][v] trên mọi ô c đã điền (ghi sai điều kiện thì AND tự ra 0).
- Segment tree trên 64 lá (lá ô trống trỏ tới bitset toàn 1), mỗi truy vấn đổi 1 lá rồi tính lại 6 nút trên đường lên gốc, đáp án là popcount ở gốc.
- Độ phức tạp O(S * n^2 + q * log(n^2) * S / 64) với S = 140256.
*/
