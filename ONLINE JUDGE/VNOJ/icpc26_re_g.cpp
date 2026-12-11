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

const int MAXN = 3e5 + 5;
const int MOD = 1e9 + 7;

int tc, n, m, c, l, k;
vector<pair<int, int>> adj[MAXN];
int a[MAXN], pos[MAXN], cel[MAXN], st[MAXN], en[MAXN], cnt[MAXN];
bool inq[MAXN];
vector<int> q, t, parts;

void push(int id) {
    inq[id] = 1;
    q.push_back(id);
}

void split(int i, int j) {
    int C = cel[t[i]], s = st[C], e = en[C], mid = e - (j - i);
    if (mid == s && cnt[t[i]] == cnt[t[j - 1]])
        return;

    for (int x = j - 1, p = e; x >= i; x--) {
        int u = t[x], v = a[--p];
        swap(a[pos[u]], a[p]);
        swap(pos[u], pos[v]);
    }

    parts.clear();
    if (mid > s) {
        en[C] = mid;
        parts.push_back(C);
    }

    for (int x = i, y; x < j; x = y) {
        y = x;
        while (y < j && cnt[t[y]] == cnt[t[x]])
            y++;

        int id = parts.empty() ? C : k++;
        st[id] = mid + x - i;
        en[id] = mid + y - i;
        for (int z = x; z < y; z++)
            cel[t[z]] = id;
        parts.push_back(id);
    }

    if (inq[C]) {
        for (int id : parts)
            if (id != C)
                push(id);
        return;
    }

    int big = parts[0];
    for (int id : parts)
        if (en[id] - st[id] > en[big] - st[big])
            big = id;
    for (int id : parts)
        if (id != big)
            push(id);
}

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> n >> m >> c >> l;
        for (int i = 1; i <= n; i++)
            adj[i].clear();

        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        for (int i = 0; i < n; i++) {
            a[i] = i + 1;
            pos[i + 1] = i;
            cel[i + 1] = 0;
        }
        k = 1;
        st[0] = 0;
        en[0] = n;
        push(0);

        while (!q.empty()) {
            int b = q.back();
            q.pop_back();
            inq[b] = 0;

            t.clear();
            for (int i = st[b]; i < en[b]; i++)
                for (auto [u, w] : adj[a[i]]) {
                    if (!cnt[u])
                        t.push_back(u);
                    cnt[u] += w;
                }

            sort(t.begin(), t.end(), [](int x, int y) {
                return cel[x] != cel[y] ? cel[x] < cel[y] : cnt[x] < cnt[y];
            });

            for (int i = 0, j; i < (int)t.size(); i = j) {
                j = i;
                while (j < (int)t.size() && cel[t[j]] == cel[t[i]])
                    j++;
                split(i, j);
            }

            for (int u : t)
                cnt[u] = 0;
        }

        cout << k << "\n";
        for (int i = 1; i <= n; i++)
            cout << cel[i] + 1 << " \n"[i == n];
    }

    return 0;
}

/*
- Sau khi dịch chuyển, người đi đứng ở một đỉnh ngẫu nhiên đều, không phụ thuộc đỉnh xuất phát, nên điều kiện với các X có b0 = 1 chỉ còn c / S(u) = c / S(v), tức S(u) = S(v).
- Cộng xác suất theo bước cuối thì cách chia cũng không phân biệt được với độ dài l - 1, nên P(u, (g0, 0, g1, ...)) = W(u, G_g1) / S(u) * (phần chỉ phụ thuộc g1 và phần đuôi, có đuôi làm nó > 0), với W(u, G) = tổng trọng số cạnh từ u vào nhóm G.
- Vậy cách chia hợp lệ khi và chỉ khi các đỉnh cùng nhóm có W(u, G) bằng nhau với mọi nhóm G (khi đó S cũng bằng nhau, và chiều ngược lại đúng bằng quy nạp), nên c và l không ảnh hưởng gì.
- Tìm cách chia thô nhất như vậy: bắt đầu với 1 nhóm, mỗi lần lấy một nhóm B trong stack, cộng cnt[u] += w với mọi cạnh (u, v) có v thuộc B, rồi tách mỗi nhóm có đỉnh bị chạm theo giá trị cnt (đỉnh không bị chạm coi như cnt = 0).
- Khi tách nhóm C: nếu C còn trong stack thì đẩy hết các phần mới, ngược lại đẩy mọi phần trừ phần lớn nhất (W vào phần đó = W vào C trừ W vào các phần kia), nên mỗi đỉnh chỉ nằm trong nhóm được lấy ra O(log n) lần.
- Mỗi nhóm là một đoạn liên tiếp trong mảng a, chỉ dời các đỉnh bị chạm về cuối đoạn nên chi phí tách tỉ lệ với số đỉnh bị chạm; độ phức tạp O((n + m) log^2 n).
*/
