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

const int MAXC = 150;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const double TL = 4.3;

struct state {
    short st[12][12], h[12], mn[12], tg, bad;
    char pos[MAXC];
};

struct node {
    state x;
    int g, f, p, c, d;
};

int H, W, N, ans = INF, dep, cnt;
double lim = TL;
bool stop;
int zob[12][12][MAXC];
state s0;
vector<int> par, mc, md;
vector<pair<int, int>> res, path;
unordered_map<int, int> tt;
auto t0 = chrono::steady_clock::now();

double clk() {
    return chrono::duration<double>(chrono::steady_clock::now() - t0).count();
}

void calc(state &x, int s) {
    x.mn[s] = 1000;
    for (int i = 0; i < x.h[s]; i++)
        if (x.st[s][i] < x.mn[s])
            x.mn[s] = x.st[s][i];
}

void push(state &x, int d, int c) {
    if (x.mn[d] < c)
        x.bad++;
    x.st[d][x.h[d]++] = c;
    if (c < x.mn[d])
        x.mn[d] = c;
    x.pos[c] = d;
}

int pop(state &x, int s) {
    int c = x.st[s][--x.h[s]];
    calc(x, s);
    if (x.mn[s] < c)
        x.bad--;
    return c;
}

void norm(state &x) {
    while (x.tg <= N) {
        int s = x.pos[x.tg];
        if (x.st[s][x.h[s] - 1] != x.tg)
            break;
        pop(x, s);
        x.tg++;
    }
}

void mv(state &x, int s, int d) {
    push(x, d, pop(x, s));
    norm(x);
}

int good(state &x, int s, int c) {
    int u = -1;
    for (int d = 0; d < W; d++)
        if (d != s && x.h[d] < H && x.mn[d] > c && (u < 0 || x.mn[d] < x.mn[u]))
            u = d;
    return u;
}

int worst(state &x, int s) {
    int v = -1;
    for (int d = 0; d < W; d++)
        if (d != s && x.h[d] < H && (v < 0 || x.mn[d] > x.mn[v]))
            v = d;
    return v;
}

bool blk(state &x, int s) {
    return x.h[s] >= 2 && x.mn[s] < x.st[s][x.h[s] - 1];
}

int run(state x, vector<pair<int, int>> *p, int q) {
    int k = 0;
    while (x.tg <= N) {
        int t = x.pos[x.tg], s = t, d = good(x, t, x.st[t][x.h[t] - 1]);
        if (d < 0 && q) {
            int gap = INF;
            for (int i = 0; i < W; i++) {
                if (i == t || !blk(x, i))
                    continue;
                int e = good(x, i, x.st[i][x.h[i] - 1]);
                if (e >= 0 && x.mn[e] - x.st[i][x.h[i] - 1] < gap) {
                    gap = x.mn[e] - x.st[i][x.h[i] - 1];
                    s = i;
                    d = e;
                }
            }
        }

        if (d < 0) {
            s = t;
            d = worst(x, t);
        }
        if (d < 0)
            return INF;

        if (p)
            p->push_back({x.st[s][x.h[s] - 1], d});
        mv(x, s, d);
        k++;
    }
    return k;
}

int val(state &x, int &q) {
    int a = run(x, nullptr, 0), b = run(x, nullptr, 1);
    q = b < a;
    return min(a, b);
}

int hsh(state &x) {
    int r = 0;
    for (int s = 0; s < W; s++)
        for (int i = 0; i < x.h[s]; i++)
            r ^= zob[s][i][x.st[s][i]];
    return r;
}

void save(int p, int c, int d, state &x, int q) {
    res.clear();
    for (int v = p; v > 0; v = par[v])
        res.push_back({mc[v], md[v]});
    reverse(res.begin(), res.end());
    res.push_back({c, d});
    run(x, &res, q);
}

bool beam(int B, double tb) {
    par.assign(1, -1);
    mc.assign(1, 0);
    md.assign(1, 0);

    vector<node> cur(1);
    cur[0].x = s0;
    cur[0].g = cur[0].p = 0;
    bool cut = false;

    while (!cur.empty()) {
        vector<node> nxt;
        for (auto &u : cur) {
            if (clk() > tb)
                return false;

            int t = u.x.pos[u.x.tg];
            vector<pair<int, int>> ch;
            for (int d = 0; d < W; d++)
                if (d != t && u.x.h[d] < H)
                    ch.push_back({t, d});

            for (int i = 0; i < W; i++) {
                if (i == t || !blk(u.x, i))
                    continue;
                int e = good(u.x, i, u.x.st[i][u.x.h[i] - 1]);
                if (e >= 0)
                    ch.push_back({i, e});
            }

            for (auto [s, d] : ch) {
                int c = u.x.st[s][u.x.h[s] - 1], q = 0;
                node v;
                v.x = u.x;
                mv(v.x, s, d);
                v.g = u.g + 1;
                v.p = u.p;
                v.c = c;
                v.d = d;

                v.f = v.g + (v.x.tg > N ? 0 : val(v.x, q));
                if (v.f < ans) {
                    ans = v.f;
                    save(u.p, c, d, v.x, q);
                }

                if (v.x.tg <= N && v.g + v.x.bad < ans)
                    nxt.push_back(v);
            }
        }

        vector<int> id(nxt.size());
        iota(id.begin(), id.end(), 0);
        sort(id.begin(), id.end(), [&](int i, int j) {
            if (nxt[i].f != nxt[j].f)
                return nxt[i].f < nxt[j].f;
            return nxt[i].g + nxt[i].x.bad < nxt[j].g + nxt[j].x.bad;
        });

        cur.clear();
        unordered_set<int> vis;
        for (int i : id) {
            if (!vis.insert(hsh(nxt[i].x)).second)
                continue;
            if ((int)cur.size() == B) {
                cut = true;
                break;
            }

            par.push_back(nxt[i].p);
            mc.push_back(nxt[i].c);
            md.push_back(nxt[i].d);
            nxt[i].p = par.size() - 1;
            cur.push_back(nxt[i]);
        }
    }

    return !cut;
}

bool dfs(state &x, int g, int lst) {
    if (x.tg > N)
        return true;
    if (g + x.bad > dep)
        return false;
    if ((++cnt & 1023) == 0 && clk() > lim) {
        stop = true;
        return false;
    }

    int hs = hsh(x);
    auto it = tt.find(hs);
    if (it != tt.end() && it->second <= g)
        return false;
    tt[hs] = g;

    int t = x.pos[x.tg];
    for (int k = 0; k < W; k++) {
        int s = (t + k) % W;
        if (!x.h[s])
            continue;

        int c = x.st[s][x.h[s] - 1];
        if (c == lst)
            continue;

        bool e = false;
        for (int d = 0; d < W; d++) {
            if (d == s || x.h[d] == H)
                continue;
            if (!x.h[d]) {
                if (e || x.h[s] == 1)
                    continue;
                e = true;
            }

            state y = x;
            mv(y, s, d);
            path.push_back({c, d});
            if (dfs(y, g + 1, c))
                return true;
            path.pop_back();
            if (stop)
                return false;
        }
    }

    return false;
}

signed main() {
    fastIO;
    cin >> H >> W >> N;

    vector<vector<int>> a(H + 1, vector<int>(W));
    for (int r = H; r >= 1; r--)
        for (int j = 0; j < W; j++)
            cin >> a[r][j];

    s0.tg = 1;
    s0.bad = 0;
    for (int j = 0; j < W; j++) {
        s0.h[j] = 0;
        s0.mn[j] = 1000;
        for (int r = 1; r <= H; r++)
            if (a[r][j])
                push(s0, j, a[r][j]);
    }
    norm(s0);

    mt19937_64 rng(2026);
    for (int s = 0; s < 12; s++)
        for (int i = 0; i < 12; i++)
            for (int c = 0; c < MAXC; c++)
                zob[s][i][c] = rng();

    if (s0.tg <= N) {
        double tb = N <= 30 ? TL / 3 : TL;
        for (int B = 1; clk() < tb; B *= 2)
            if (beam(B, tb) || ans == s0.bad)
                break;

        if (ans == INF)
            lim = TL + 0.3;

        if (N <= 30 || ans == INF)
            for (dep = s0.bad; dep < ans && !stop; dep++) {
                tt.clear();
                path.clear();
                if (dfs(s0, 0, -1)) {
                    ans = dep;
                    res = path;
                    break;
                }
            }
    }

    cout << res.size() << endl;
    for (auto [c, d] : res)
        cout << c << " " << d + 1 << endl;

    return 0;
}

/*
- Container nào đang nằm trên một container nhỏ hơn (trong cùng cột) thì phải bị chuyển ít nhất một lần, nên số container như vậy (bad) là cận dưới của số thao tác còn lại.
- Chuyển sớm: một container đang chắn ở đỉnh cột mà có cột đích với min > nó thì chuyển luôn sang đó không bao giờ phí, vì đằng nào nó cũng phải chuyển và chuyển xong thì không phải chuyển lại.
- run(q = 0): chuyển container chắn trên đỉnh cột chứa container cần lấy sang cột có min > nó và min nhỏ nhất, không có thì sang cột có min lớn nhất; run(q = 1): giống vậy nhưng khi container đó không có chỗ tốt thì làm một bước chuyển sớm ở cột khác trước.
- Beam search: con của một trạng thái gồm các cột đích cho container chắn đó và các bước chuyển sớm ở cột khác, chấm bằng số bước đã đi + min hai lần run, giữ B trạng thái tốt nhất (bỏ trùng bằng hash), B tăng dần 1, 2, 4, ... tới khi hết giờ; lời giải tốt nhất gặp trong các lần run được lưu lại.
- N <= 30 thì chạy thêm IDA* cho phép chuyển mọi container trên đỉnh, cận dưới là bad, nhớ các trạng thái đã thăm bằng hash, tìm được thì là tối ưu.
*/
