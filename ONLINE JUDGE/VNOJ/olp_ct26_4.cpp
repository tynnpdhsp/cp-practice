// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#pragma GCC optimize("O3,unroll-loops")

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

const int MAXN = 5e4 + 5;
const int MOD = 1e9 + 7;
const int ID[7][7] = {
    {0, 0, 1, 2, 3, 4, 5},
    {0, 0, 6, 7, 8, 9, 10},
    {0, 0, 0, 11, 12, 13, 14},
    {0, 0, 0, 0, 15, 16, 17},
    {0, 0, 0, 0, 0, 18, 19},
    {0, 0, 0, 0, 0, 0, 20},
    {0, 0, 0, 0, 0, 0, 0}
};

struct node {
    int L, R, sz, pri;
    char ch;
    bool o, lazy, dirty;
    unsigned f[2][21];
};

int n, m, q, root;
string s, t;
node tr[MAXN];
unsigned v[7];
mt19937 rng(time(0));

void calc(unsigned *res, unsigned *pa, char c, unsigned *pb) {
    unsigned a[7][7], b[7][7], y[7][7];
    for (int i = 0; i < 7; i++) {
        b[i][i] = 1;
        for (int j = i + 1; j < 7; j++) {
            a[i][j] = pa[ID[i][j]];
            b[i][j] = pb[ID[i][j]];
        }
    }

    for (int i = 0; i < 6; i++) {
        unsigned mask = t[i] == c ? ~0u : 0u;
        for (int j = i + 1; j < 7; j++) {
            unsigned x = b[i][j] + (b[i + 1][j] & mask);
            y[i][j] = x >= MOD ? x - MOD : x;
        }
    }

    for (int i = 0; i < 6; i++)
        for (int j = i + 1; j < 7; j++) {
            unsigned long long sum = (unsigned long long) a[i][j] + y[i][j];
            for (int k = i + 1; k < j; k++)
                sum += (unsigned long long) a[i][k] * y[k][j];
            res[ID[i][j]] = sum % MOD;
        }
}

void pull(int u) {
    node &x = tr[u], &l = tr[x.L], &r = tr[x.R];
    x.sz = l.sz + r.sz + 1;
    calc(x.f[x.o], l.f[l.o], x.ch, r.f[r.o]);
    calc(x.f[!x.o], r.f[!r.o], x.ch, l.f[!l.o]);
}

void flip(int u) {
    if (!u)
        return;

    swap(tr[u].L, tr[u].R);
    tr[u].o ^= 1;
    tr[u].lazy ^= 1;
}

void push(int u) {
    if (tr[u].lazy) {
        flip(tr[u].L);
        flip(tr[u].R);
        tr[u].lazy = 0;
    }
}

void split(int u, int k, int &a, int &b) {
    if (!u) {
        a = b = 0;
        return;
    }

    push(u);
    node &x = tr[u];
    if (tr[x.L].sz < k) {
        split(x.R, k - tr[x.L].sz - 1, x.R, b);
        a = u;
    }
    else {
        split(x.L, k, a, x.L);
        b = u;
    }

    x.sz = tr[x.L].sz + tr[x.R].sz + 1;
    x.dirty = 1;
}

int merge(int a, int b) {
    if (!a || !b)
        return a + b;

    if (tr[a].pri > tr[b].pri) {
        push(a);
        tr[a].R = merge(tr[a].R, b);
        tr[a].sz = tr[tr[a].L].sz + tr[tr[a].R].sz + 1;
        tr[a].dirty = 1;
        return a;
    }

    push(b);
    tr[b].L = merge(a, tr[b].L);
    tr[b].sz = tr[tr[b].L].sz + tr[tr[b].R].sz + 1;
    tr[b].dirty = 1;
    return b;
}

void fix(int u) {
    if (!tr[u].dirty)
        return;

    push(u);
    fix(tr[u].L);
    fix(tr[u].R);
    pull(u);
    tr[u].dirty = 0;
}

void upd(int u, int k, char c) {
    push(u);
    int x = tr[tr[u].L].sz + 1;
    if (k < x)
        upd(tr[u].L, k, c);
    else if (k > x)
        upd(tr[u].R, k - x, c);
    else
        tr[u].ch = c;

    pull(u);
}

void add(char c) {
    for (int j = 6; j >= 1; j--)
        if (t[j - 1] == c)
            v[j] = (v[j] + v[j - 1]) % MOD;
}

void mul(unsigned *a) {
    for (int j = 6; j >= 1; j--) {
        unsigned long long sum = v[j];
        for (int i = 0; i < j; i++)
            sum += (unsigned long long) v[i] * a[ID[i][j]];
        v[j] = sum % MOD;
    }
}

void get(int u, int l, int r) {
    if (!u || l > tr[u].sz || r < 1)
        return;

    if (l <= 1 && tr[u].sz <= r) {
        mul(tr[u].f[tr[u].o]);
        return;
    }

    push(u);
    int k = tr[tr[u].L].sz + 1;
    get(tr[u].L, l, r);
    if (l <= k && k <= r)
        add(tr[u].ch);
    get(tr[u].R, l - k, r - k);
}

signed main() {
    fastIO;
    cin >> n >> m >> s >> t >> q;
    while (t.size() < 6)
        t += '#';

    vector<int> st;
    for (int i = 1; i <= n; i++) {
        tr[i].ch = s[i - 1];
        tr[i].pri = rng();
        tr[i].dirty = 1;

        int last = 0;
        while (!st.empty() && tr[st.back()].pri < tr[i].pri) {
            last = st.back();
            st.pop_back();
        }

        tr[i].L = last;
        if (!st.empty())
            tr[st.back()].R = i;
        st.push_back(i);
    }

    root = st[0];
    fix(root);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int i;
            char c;
            cin >> i >> c;
            upd(root, i, c);
        }
        else {
            int l, r;
            cin >> l >> r;

            if (type == 2) {
                int a, b, x;
                split(root, l - 1, a, b);
                split(b, r - l + 1, x, b);
                flip(x);
                root = merge(a, merge(x, b));
                fix(root);
            }
            else {
                v[0] = 1;
                for (int i = 1; i < 7; i++)
                    v[i] = 0;

                get(root, l, r);
                cout << v[m] << endl;
            }
        }
    }

    return 0;
}

/*
- f[a][b] của một đoạn = số dãy con của đoạn trùng với t[a..b-1] (f[a][a] = 1), ghép đoạn X rồi Y thì f[a][b] = tổng f_X[a][k] * f_Y[k][b] với a <= k <= b.
- Giữ S bằng implicit treap, mỗi nút lưu f của cây con theo cả chiều xuôi và chiều ngược (o cho biết mảng nào là chiều xuôi), đảo một cây con chỉ cần đổi 2 con, lật o và đánh dấu lazy.
- Truy vấn 2 tách đoạn [l, r] ra rồi đảo, lúc tách/ghép chỉ đánh dấu dirty, ghép xong mới tính lại các nút dirty (fix) để mỗi nút chỉ tính 1 lần.
- Truy vấn 1 đi xuống nút i rồi tính lại ngược lên, truy vấn 3 đi từ gốc xuống và nhân dần vector hàng 0 với f của các cây con nằm trọn trong [l, r].
- f lưu nén 21 ô phía trên đường chéo, lúc nhân mới bung ra mảng 7x7.
- Độ phức tạp O((n + q) * log n * m^3).
*/
