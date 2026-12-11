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

const int MAXN = 1e5 + 5;
const int MOD = 1e9 + 7;
const int INF = 1e18;

int n, d, g, r, q, p, m;
int x[MAXN], f[MAXN], st[4 * MAXN];
vector<int> b;

void update(int id, int l, int r, int pos, int val) {
    if (l == r) {
        st[id] = val;
        return;
    }

    int mid = (l + r) >> 1;
    if (pos <= mid)
        update(2*id, l, mid, pos, val);
    else
        update(2*id + 1, mid + 1, r, pos, val);

    st[id] = min(st[2*id], st[2*id + 1]);
}

int get(int id, int l, int r, int u, int v) {
    if (l > v || r < u)
        return INF;

    if (l >= u && r <= v)
        return st[id];

    int mid = (l + r) >> 1;
    return min(get(2*id, l, mid, u, v), get(2*id + 1, mid + 1, r, u, v));
}

int query(int lo, int hi) {
    if (lo > hi)
        return min(query(lo, p - 1), query(0, hi));

    int u = lower_bound(b.begin(), b.end(), lo) - b.begin() + 1;
    int v = upper_bound(b.begin(), b.end(), hi) - b.begin();
    return get(1, 1, m, u, v);
}

signed main() {
    fastIO;
    cin >> n >> d >> g >> r >> q;
    p = g + r;

    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        b.push_back(x[i] % p);
    }

    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    m = b.size();

    for (int i = 1; i < 4 * MAXN; i++)
        st[i] = INF;

    for (int i = n; i >= 1; i--) {
        int k = query((x[i] + g) % p, (x[i] + p - 1) % p);

        if (k == INF)
            f[i] = d - x[i];
        else
            f[i] = x[k] - x[i] + p - (x[k] - x[i]) % p + f[k];

        int pos = lower_bound(b.begin(), b.end(), x[i] % p) - b.begin() + 1;
        update(1, 1, m, pos, i);
    }

    while (q--) {
        int s;
        cin >> s;

        int k = query((g - s % p + p) % p, p - 1 - s % p);

        if (k == INF)
            cout << s + d << " ";
        else
            cout << s + x[k] + p - (s + x[k]) % p + f[k] << " ";
    }

    return 0;
}

/*
- Mọi đèn cùng chuyển xanh tại các thời điểm chia hết cho p = g + r, nên sau khi chờ ở đèn i thì luôn đi tiếp vào thời điểm chia hết cho p => f[i] là thời gian từ đèn i tới trường trong trường hợp đó.
- Từ đèn i, đèn phải dừng tiếp theo là đèn k > i đầu tiên có (x[k] - x[i]) mod p >= g, tức x[k] mod p thuộc đoạn vòng [x[i] + g, x[i] + p - 1] (mod p): f[i] = x[k] - x[i] + thời gian chờ + f[k], không có k thì f[i] = d - x[i].
- Duyệt i từ n về 1, segment tree trên các giá trị x mod p (đã nén) lưu chỉ số đèn nhỏ nhất để tìm k.
- Bạn xuất phát lúc s dừng ở đèn k đầu tiên có (s + x[k]) mod p >= g, tìm tương tự rồi cộng f[k].
- Độ phức tạp O((n + q) log n).
*/
