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

int n;
string s;
string w[3] = {"Alpha", "Bravo", "Charlie"};

signed main() {
    fastIO;
    cin >> n >> s;

    for (int i = 0; i < n; i++)
        cout << w[s[i] - 'A'] << " \n"[i == n - 1];

    return 0;
}

/*
- Ký tự s[i] - 'A' cho ra chỉ số 0, 1, 2 ứng với Alpha, Bravo, Charlie; độ phức tạp O(n).
*/
