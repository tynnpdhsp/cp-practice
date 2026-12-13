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

int ans;
string s, dir = "DULR";
bool vis[9][9];
int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void dfs(int x, int y, int k) {
    if (x == 7 && y == 1) {
        ans += k == 48;
        return;
    }

    if (vis[x - 1][y] && vis[x + 1][y] && !vis[x][y - 1] && !vis[x][y + 1])
        return;
    if (vis[x][y - 1] && vis[x][y + 1] && !vis[x - 1][y] && !vis[x + 1][y])
        return;

    vis[x][y] = 1;
    for (int i = 0; i < 4; i++) {
        if (s[k] != '?' && s[k] != dir[i])
            continue;

        int u = x + dx[i], v = y + dy[i];
        if (!vis[u][v])
            dfs(u, v, k + 1);
    }
    vis[x][y] = 0;
}

signed main() {
    fastIO;
    cin >> s;

    for (int i = 0; i < 9; i++)
        vis[0][i] = vis[8][i] = vis[i][0] = vis[i][8] = 1;

    dfs(1, 1, 0);
    cout << ans << "\n";

    return 0;
}

/*
- Quay lui trên lưới 7x7, viền ngoài đánh dấu đã thăm để khỏi kiểm tra biên.
- Tới ô đích (dưới trái) thì dừng luôn, chỉ đếm khi đủ 48 bước.
- Nếu trên dưới đều bị chặn mà trái phải đều trống (hoặc ngược lại) thì đường đi đã chia lưới làm 2 phần, không thể thăm hết nên cắt nhánh.
*/
