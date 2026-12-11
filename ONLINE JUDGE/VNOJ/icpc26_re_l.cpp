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

const int MAXN = 55;
const int MOD = 1e9 + 7;
const int INF = 1e9;

int tc, n;
bool vis[MAXN][MAXN];
int val[MAXN][MAXN], typ[MAXN][MAXN];
vector<vector<int>> P;
vector<array<int, 2>> Q;
map<vector<int>, int> memo;

map<int, array<vector<int>, 2>> split(vector<int> &w, int q) {
    map<int, array<vector<int>, 2>> res;
    auto [l, r] = Q[q];
    for (int x : w) {
        auto &p = P[x >> 4];
        int R = x & 15;
        for (int t = 0; t < 2; t++) {
            int pos = l;
            for (int i = l; i <= r; i++)
                if (t ? p[i] < p[pos] : p[i] > p[pos])
                    pos = i;

            int cnt = 0;
            for (int i = 0; i < 4; i++)
                if ((R >> i & 1) && p[i] < p[pos])
                    cnt++;
            res[(R >> pos & 1 ? 0 : 8) + cnt][t].push_back(x | 1 << pos);
        }
    }
    return res;
}

int solve(vector<int> w, int done);

int cost(array<vector<int>, 2> &g, int done) {
    if (g[1].empty())
        return solve(g[0], done);
    if (g[0].empty())
        return solve(g[1], done);

    int a = solve(g[0], done), b = solve(g[1], done);
    return min(max(a, b + 1), max(a + 1, b));
}

int worst(vector<int> &w, int q, int done) {
    int res = 0;
    for (auto &[o, g] : split(w, q))
        res = max(res, cost(g, done | 1 << q));
    return res;
}

int solve(vector<int> w, int done) {
    if (done == 63)
        return 0;

    sort(w.begin(), w.end());
    vector<int> key = w;
    key.push_back(done);
    if (memo.count(key))
        return memo[key];

    int res = INF;
    for (int q = 0; q < 6; q++)
        if (!(done >> q & 1))
            res = min(res, worst(w, q, done));
    return memo[key] = res;
}

int ask(int l, int r) {
    cout << "? " << l + 1 << " " << r + 1 << "\n" << flush;
    int v;
    cin >> v;
    if (v == -1)
        exit(0);
    return v;
}

int say(int l, int r, int v, int t) {
    cout << (t ? "! min" : "! max") << "\n" << flush;
    int ok;
    cin >> ok;
    if (ok == -1)
        exit(0);

    vis[l][r] = 1;
    val[l][r] = v;
    typ[l][r] = ok ? t : !t;
    return typ[l][r];
}

void group(int base) {
    vector<int> w, s;
    for (int i = 0; i < 24; i++)
        w.push_back(i << 4);

    for (int done = 0; done != 63;) {
        int q = -1, best = INF;
        for (int i = 0; i < 6; i++)
            if (!(done >> i & 1)) {
                int c = worst(w, i, done);
                if (c < best)
                    best = c, q = i;
            }

        int l = base + Q[q][0], r = base + Q[q][1];
        int v = ask(l, r);
        int cnt = lower_bound(s.begin(), s.end(), v) - s.begin();
        bool old = cnt < (int)s.size() && s[cnt] == v;
        auto g = split(w, q)[(old ? 0 : 8) + cnt];
        done |= 1 << q;

        int t = g[0].empty();
        if (!g[0].empty() && !g[1].empty()) {
            int a = solve(g[0], done), b = solve(g[1], done);
            t = max(a + 1, b) < max(a, b + 1);
        }

        w = g[say(l, r, v, t)];
        if (!old)
            s.insert(s.begin() + cnt, v);
    }
}

signed main() {
    fastIO;

    vector<int> p = {0, 1, 2, 3};
    do P.push_back(p);
    while (next_permutation(p.begin(), p.end()));
    for (int l = 0; l < 4; l++)
        for (int r = l + 1; r < 4; r++)
            Q.push_back({l, r});

    cin >> tc;
    while (tc--) {
        cin >> n;
        memset(vis, 0, sizeof vis);

        int k = (n - 1) / 3;
        for (int i = 0; i < k; i++)
            group(3 * i);

        for (int i = 3 * k; i + 1 < n; i++)
            say(i, i + 1, ask(i, i + 1), 0);

        for (int l = 0; l < n; l++)
            for (int r = l + 2; r < n; r++)
                if (!vis[l][r]) {
                    int v = ask(l, r), x = val[l][l + 1];
                    say(l, r, v, typ[l][l + 1] ? v <= x : v < x);
                }
    }

    return 0;
}

/*
- Đã hỏi một đoạn con dài >= 2 nằm trong [l, r] và biết max M của nó thì đoán chắc được [l, r]: v >= M là max, ngược lại là min (biết min m thì v <= m là min), nên mọi đoạn dài >= 3 hỏi sau cặp (l, l + 1) đều đoán đúng, chỉ n - 1 cặp kề nhau có thể sai.
- Chia các cặp kề thành nhóm 3 cặp liên tiếp (4 phần tử, 2 nhóm cạnh nhau chung 1 phần tử), mỗi nhóm chơi tối ưu trò chơi chỉ gồm 6 đoạn của 4 phần tử đó: trạng thái là tập thứ tự (trong 24 hoán vị) còn khớp với mọi câu trả lời, kèm phần tử nào đã lộ giá trị; minimax + đệ quy có nhớ cho ra luôn sai <= 2 lần.
- Câu trả lời v quy về quan sát: v trùng giá trị đã lộ thứ mấy trong nhóm, hoặc là giá trị mới đứng sau bao nhiêu giá trị đã lộ; khi cả max lẫn min đều còn khả năng thì chọn đoán có kết quả xấu nhất về sau nhỏ hơn.
- Đại ý cách chơi: hỏi cặp giữa trước, rồi các đoạn chứa nó (đoán chắc), cuối cùng 2 cặp ngoài, đoán sao cho nếu sai thì cặp còn lại thành chắc chắn.
- Các cặp dư ở cuối (<= 2) hỏi thẳng, rồi hỏi mọi đoạn còn lại dựa vào cặp (l, l + 1); tổng số lần sai <= 2 * ((n - 1) / 3) + (n - 1) % 3 <= ceil(2n / 3).
- Độ phức tạp O(n^2) mỗi test: n(n - 1) / 2 lượt hỏi, mỗi lượt O(1); minimax của nhóm 4 phần tử chỉ có 3191 trạng thái, tính 1 lần rồi dùng chung cho mọi nhóm, mọi test.
*/
