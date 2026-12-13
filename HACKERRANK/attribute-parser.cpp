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

int n, q;
string s, a, e, v;
vector<string> st;
map<string, string> mp;

signed main() {
    fastIO;
    cin >> n >> q;

    while (n--) {
        cin >> s;
        if (s[1] == '/') {
            st.pop_back();
            continue;
        }

        bool end = s.back() == '>';
        string tag = s.substr(1, s.size() - 1 - end);
        st.push_back(st.empty() ? tag : st.back() + "." + tag);

        while (!end) {
            cin >> a >> e >> v;
            end = v.back() == '>';
            mp[st.back() + "~" + a] = v.substr(1, v.size() - 2 - end);
        }
    }

    while (q--) {
        cin >> s;
        cout << (mp.count(s) ? mp[s] : "Not Found!") << "\n";
    }

    return 0;
}

/*
- Mỗi dòng đọc theo token: tag mở thì push đường dẫn mới (tag1.tag2) vào stack, tag đóng thì pop.
- Mỗi thuộc tính lưu vào map với key "đường dẫn~tên" đúng dạng truy vấn (bỏ dấu nháy và dấu > ở value), truy vấn chỉ cần tra map.
*/
