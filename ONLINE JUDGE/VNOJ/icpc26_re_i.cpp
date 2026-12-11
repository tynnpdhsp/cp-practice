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

const int MAXN = 5e5 + 5;
const int MOD = 1e9 + 7;

int tc, n, k;
int r[MAXN], b[MAXN], p[MAXN], ro[MAXN], bo[MAXN], pos[MAXN];
bool del[MAXN];

signed main() {
    fastIO;
    cin >> tc;

    while (tc--) {
        cin >> n >> k;
        for (int i = 0; i < n; i++)
            cin >> r[i];
        for (int i = 0; i < n; i++)
            cin >> b[i];
        for (int i = 0; i < n; i++)
            cin >> p[i];

        iota(ro, ro + n, 0);
        iota(bo, bo + n, 0);
        sort(ro, ro + n, [](int x, int y) {
            return r[x] > r[y];
        });
        sort(bo, bo + n, [](int x, int y) {
            return b[x] > b[y];
        });

        for (int i = 0; i < n; i++) {
            pos[bo[i]] = i;
            del[i] = 0;
        }

        int sr = 0, sb = 0, j = k - 1;
        for (int i = 0; i < k; i++)
            sb += p[bo[i]];
        int ans = sb;

        for (int i = 0; i < k; i++) {
            int x = ro[i];
            del[x] = 1;
            sr += p[x];

            if (pos[x] <= j)
                sb -= p[x];
            else {
                while (del[bo[j]])
                    j--;
                sb -= p[bo[j--]];
            }
            ans = min(ans, sr + sb);
        }

        cout << ans << "\n";
    }

    return 0;
}

/*
- Tập xe đã mua luôn có dạng (i xe đầu theo r giảm dần) hợp (j xe đầu theo b giảm dần): showroom 1 bán xe chưa mua đầu tiên theo thứ tự r, các xe đứng trước nó theo r đều đã mua ở phần theo b, nên phần theo r chỉ dài thêm; showroom 2 tương tự.
- Ngược lại mọi tập như vậy có k xe đều làm được (vào showroom 1 i lần rồi showroom 2 k - i lần), nên với mỗi i = 0..k tập là i xe đầu theo r cộng k - i xe đầu theo b không nằm trong i xe đó.
- Tăng i thì xóa xe thứ i theo r khỏi thứ tự theo b: nếu nó nằm trong phần đang lấy thì chỉ trừ giá của nó, ngược lại bỏ xe cuối cùng đang lấy (con trỏ j chỉ lùi, bỏ qua xe đã xóa); đáp án là min của tổng hai phần.
- Độ phức tạp O(n log n) do sort.
*/
