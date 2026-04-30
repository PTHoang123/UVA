#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <cassert>
#include <cstring>
#include <stack>
#include <set>
#include <cmath>
#include <queue>
#include <iomanip>
#include <climits>
#include <cstdio>
#include <iostream>
#include <sstream>
using namespace std;

const int N = 35;

int d, g;
long long f[N][N][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tc = 0;
    while (cin >> d >> g) {
        if (d == -1 && g == -1) break;
        ++tc;

        if (d == 0) {
            cout << "Case " << tc << ": 1\n";
            continue;
        }

        memset(f, 0, sizeof(f));

        for (int p2 = 0; p2 <= d; ++p2) {
            f[0][p2][1] = 1;
        }

        for (int sum = 1; sum <= 2 * d; ++sum) {
            for (int p1 = 1; p1 <= d; ++p1) {
                int p2 = sum - p1;
                if (p2 < 1 || p2 > d) continue;

                long long takeFirst = 0;
                for (int len = 1; len <= g && len <= p1; ++len) {
                    takeFirst += f[p1 - len][p2][1];
                }

                long long takeSecond = 0;
                for (int len = 1; len <= g && len <= p2; ++len) {
                    takeSecond += f[p1][p2 - len][0];
                }

                f[p1][p2][0] = takeFirst;
                f[p1][p2][1] = takeSecond;
            }
        }

        long long ans = 2 * f[d][d][0];
        cout << "Case " << tc << ": " << ans << '\n';
    }

    return 0;
}