// Author: Nguyễn Ngọc Phú Tỷ (tynnp)
// GitHub: https://github.com/tynnpdhsp/cp-practice

#include <iostream>
using namespace std;

struct DB {
    string ma;
    int id, w, d, l, gf, ga, pts;
};

void capNhat(DB &t, int bt, int bb) {
    t.gf += bt;
    t.ga += bb;
    if (bt > bb) {
        t.w++;
        t.pts += 3;
    } else if (bt == bb) {
        t.d++;
        t.pts++;
    } else
        t.l++;
}

bool xepTruoc(DB x, DB y) {
    if (x.pts != y.pts)
        return x.pts > y.pts;
    if (x.gf - x.ga != y.gf - y.ga)
        return x.gf - x.ga > y.gf - y.ga;
    if (x.gf != y.gf)
        return x.gf > y.gf;
    return x.id < y.id;
}

int main() {
    int n, m, x, y;
    DB a[15];
    int p[15];
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> a[i].ma;
        a[i].id = i;
        a[i].w = a[i].d = a[i].l = a[i].gf = a[i].ga = a[i].pts = 0;
        p[i] = i;
    }

    m = n;
    if (n % 2 == 1) {
        m = n + 1;
        p[m] = 0;
    }

    for (int r = 1; r < m; r++) {
        for (int i = 1; i <= m / 2; i++) {
            int u = p[i], v = p[m + 1 - i];
            if (u == 0 || v == 0)
                continue;

            cin >> x >> y;
            capNhat(a[u], x, y);
            capNhat(a[v], y, x);
        }

        int t = p[m];
        for (int i = m; i > 2; i--)
            p[i] = p[i - 1];
        p[2] = t;
    }

    for (int i = 1; i < n; i++)
        for (int j = i + 1; j <= n; j++)
            if (xepTruoc(a[j], a[i])) {
                DB t = a[i];
                a[i] = a[j];
                a[j] = t;
            }

    cout << "CHAMP " << a[1].ma << "\n";
    for (int i = 1; i <= n; i++)
        cout << a[i].ma << " " << a[i].pts << " " << a[i].w << " " << a[i].d << " "
             << a[i].l << " " << a[i].gf << " " << a[i].ga << " " << a[i].gf - a[i].ga << "\n";
    return 0;
}
