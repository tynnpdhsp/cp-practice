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

const int MAXE = 700;
const int MOD = 1e9 + 7;

int tau, n, e, m;
int U[MAXE], V[MAXE];
vector<string> ops;

void S(int i, int j) {
    ops.push_back("S " + to_string(i) + " " + to_string(j));
}

void R(int i) {
    ops.push_back("R " + to_string(i));
}

void C(int i, int j) {
    ops.push_back("C " + to_string(i) + " " + to_string(j));
}

signed main() {
    fastIO;
    cin >> tau >> n >> e >> m;

    for (int i = 0; i < e; i++)
        cin >> U[i] >> V[i];

    int Z = n + e, ONE = n + e + 1, T = n + e + 2, BAD = n + e + 3, MUL = n + e + 4;

    S(ONE, n);
    C(ONE, Z);

    S(T, 0);
    C(T, Z);
    S(BAD, T);
    S(T, T);

    for (int u = 0; u < n; u++) {
        S(T, u);
        for (int i = 0; i < e; i++)
            if (U[i] == u)
                S(n + i, T);
        S(T, T);
    }

    for (int i = 0; i < e; i++)
        S(n + i, V[i]);

    for (int i = 0; i < e; i++) {
        S(T, n + i);
        R(T);
        S(BAD, T);
        S(T, T);
    }

    for (int v = 1; v < n; v++)
        S(v, v);

    for (int i = 0; i < e; i++)
        if (V[i] != 0) {
            C(n + i, Z);
            S(n + i, ONE);
            S(V[i], n + i);
        }

    for (int v = 1; v < n; v++) {
        S(v, ONE);
        S(T, v);
        R(T);
        S(BAD, T);
        S(T, T);
        R(v);
        S(MUL, v);
    }

    C(BAD, Z);
    C(MUL, Z);
    S(0, 0);
    S(0, MUL);
    S(0, BAD);
    S(0, BAD);
    S(T, ONE);
    S(0, T);
    S(0, T);
    R(0);

    cout << ops.size() << endl;
    for (auto &s : ops)
        cout << s << endl;

    return 0;
}

/*
- Với cạnh u -> v đặt y = W + D[u] - D[v]: D đúng <=> D[0] = 0, mọi cạnh có y >= 0 và mỗi nút v != 0 có ít nhất một cạnh vào với y = 0 (đi ngược theo các cạnh y = 0 thì D giảm dần nên luôn về tới nút 0); đường đi ngắn nhất duy nhất <=> mỗi nút v != 0 có đúng một cạnh vào với y = 0.
- Thanh ghi phụ: Z luôn bằng 0, ONE = 1 (C của -W[0] với Z), T tạm (dùng xong trả về 0), BAD gom lỗi, MUL gom các nút có >= 2 cạnh y = 0; muốn cộng x vào thanh ghi i thì đặt T = -x rồi S i T.
- Tính y của mọi cạnh ngay tại thanh ghi W, BAD -= [D[0] != 0] và BAD -= max(0, -y) với mọi cạnh; sau đó xóa thanh ghi D[v] để đếm t[v] = số cạnh vào v có y = 0 (C y Z rồi trừ ONE được -[y = 0]).
- Với mỗi v != 0: BAD -= max(0, 1 - t[v]) (không có cạnh nào), MUL -= max(0, t[v] - 1) (có >= 2 cạnh); cuối cùng b = [BAD != 0], c = [MUL != 0] và A[0] = max(0, 2 - c - 2b).
- Khoảng 9E + 10N <= 6600 lệnh, dùng N + E + 5 thanh ghi.
*/
