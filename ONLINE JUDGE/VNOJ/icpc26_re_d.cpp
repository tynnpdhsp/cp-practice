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

int n;
int pos[MAXN];
vector<int> s;
vector<pair<int, int>> res;

void add(int a, int b, int d) {
    for (int v = a; (b - v) * d >= 0; v += d)
        s.push_back(v);
}

void build(int m) {
    if (m == 0)
        return;

    int t = (m + 1) / 4;
    add(4 * t - 4, 2 * t, -2);
    s.push_back(4 * t - 2);
    add(2 * t - 3, 1, -2);
    s.push_back(4 * t - 1);
    add(1, 2 * t - 3, 2);
    add(2 * t, 4 * t - 4, 2);
    s.push_back(m % 4 ? 2 * t - 1 : 4 * t);
    add(4 * t - 3, 2 * t + 1, -2);
    s.push_back(4 * t - 2);
    add(2 * t - 2, 2, -2);
    s.push_back(2 * t - 1);
    s.push_back(4 * t - 1);
    add(2, 2 * t - 2, 2);
    add(2 * t + 1, 4 * t - 3, 2);
    if (m % 4 == 0) {
        s.push_back(2 * t - 1);
        s.push_back(4 * t);
    }

    for (int i = 1; i <= 2 * m; i++) {
        int k = s[i - 1];
        if (!pos[k])
            pos[k] = i;
        else {
            res.push_back({pos[k] + m + 1, i + m + 1});
            res.push_back({k + 1, k + 1});
        }
    }
}

signed main() {
    fastIO;
    cin >> n;

    int odd = n * (n + 1) / 2 % 2;
    if (odd && n % 3 == 1)
        build((n - 1) / 3);
    else {
        int c = odd ? (n + 1) % 3 : n % 3;
        int m = (n - 4 * c - 2 * odd) / 3;

        if (m) {
            build(m - 1);
            res.push_back({3 * m - 1, 3 * m});
            res.push_back({1, 1});
        }

        for (int v = 3 * m + 1; v < 3 * m + 4 * c; v += 4) {
            res.push_back({v + 2, v + 3});
            res.push_back({v, v + 1});
            res.push_back({1, 1});
        }

        if (odd)
            res.push_back({n - 1, n});
    }

    cout << res.size() << endl;
    for (auto [a, b] : res)
        cout << a << " " << b << endl;

    return 0;
}

/*
- Mỗi số còn lại cuối cùng được tạo từ một nhóm số ban đầu: nhóm k số tốn k - 1 thao tác, nên số thao tác = n - (số nhóm), cần chia 1..n thành nhiều nhóm nhất.
- |a - b| cùng tính chẵn lẻ với a + b nên tổng cuối >= T mod 2 (T = n(n + 1) / 2), và đạt được: T chẵn thì mọi nhóm về 0, T lẻ thì đúng một nhóm về 1, các nhóm còn lại về 0.
- Nhóm về được 0 khi chia được thành 2 phần tổng bằng nhau (cứ lấy 1 số mỗi phần trừ nhau, số dư bỏ lại phần lớn hơn); các số ban đầu khác nhau nên nhóm có >= 3 số, nhóm 3 số là (x, y, x + y); nhóm về 1 nhỏ nhất là {1} hoặc {x, x + 1}.
- Suy ra số nhóm <= n / 3 nếu T chẵn, <= 1 + (n - 1) / 3 nếu T lẻ (khi đó nếu n mod 3 = 1 thì bắt buộc {1} đứng riêng và 2..n chia hết thành bộ (x, y, x + y)).
- build(m) chia 2..3m + 1 thành m bộ (x, y, x + y) với m mod 4 = 0 hoặc 3: dựng dãy dài 2m chứa mỗi số k = 1..m hai lần ở vị trí i < j với j - i = k + 1 (ghép từ các đoạn tăng/giảm bước 2, lồng nhau quanh vài số lẻ loi), rồi lấy bộ (k + 1, i + m + 1, j + m + 1).
- 1..3m (m mod 4 = 0 hoặc 1) = bộ (1, 3m - 1, 3m) + build(m - 1); phần còn lại ở cuối dùng khối 4 số liên tiếp (v + (v + 3) = (v + 1) + (v + 2)) và cặp {n - 1, n} khi T lẻ; trường hợp T lẻ, n mod 3 = 1 là {1} + build((n - 1) / 3).
- Bộ (x, y, x + y) làm (y, x + y) rồi (x, x); khối 4 số làm (v + 2, v + 3), (v, v + 1), (1, 1). Độ phức tạp O(n).
*/
