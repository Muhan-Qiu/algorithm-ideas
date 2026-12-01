// 分享稿正文所用的最终实现（与文章代码块一致）
// 编译：g++ -O2 -std=c++17 最终版.cpp -o final
#include <algorithm>
#include <iostream>
#include <utility>
using namespace std;

// C(a, b) = binom(a+b, a)：从 (0,0) 到 (a,b) 的单调路径数
long long C(int a, int b) {
    long long r = 1;
    for (int i = 1; i <= a; i++) r = r * (b + i) / i;
    return r;
}

long long solve(int n, int m, int cx, int cy) {
    const int dx[9] = {0, 1, 1, -1, -1, 2, 2, -2, -2};
    const int dy[9] = {0, 2, -2, 2, -2, 1, -1, 1, -1};

    pair<int, int> q[9];
    int k = 0;
    for (int i = 0; i < 9; i++) {
        int x = cx + dx[i], y = cy + dy[i];
        if (0 <= x && x <= n && 0 <= y && y <= m) q[k++] = {x, y};
    }
    sort(q, q + k);

    // S[i]：起点到第 i 个点；E[i]：第 i 个点到终点
    // P[i][j]：第 i 个点到第 j 个点；不可比时保持 0
    long long S[9], E[9], P[9][9] = {};
    for (int i = 0; i < k; i++) {
        S[i] = C(q[i].first, q[i].second);
        E[i] = C(n - q[i].first, m - q[i].second);
        for (int j = i + 1; j < k; j++)
            if (q[i].second <= q[j].second)
                P[i][j] = C(q[j].first - q[i].first, q[j].second - q[i].second);
    }

    long long ans = C(n, m);

    // 一阶：经过一个点
    for (int i = 0; i < k; i++) ans -= S[i] * E[i];

    // 二阶：经过两个点
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            if (q[j].second < q[i].second) continue;
            ans += S[i] * P[i][j] * E[j];
        }

    // 三阶：经过三个点
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            if (q[j].second < q[i].second) continue;
            for (int l = j + 1; l < k; l++) {
                if (q[l].second < q[j].second) continue;
                ans -= S[i] * P[i][j] * P[j][l] * E[l];
            }
        }

    // 四阶：经过四个点
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++) {
            if (q[j].second < q[i].second) continue;
            for (int l = j + 1; l < k; l++) {
                if (q[l].second < q[j].second) continue;
                for (int r = l + 1; r < k; r++) {
                    if (q[r].second < q[l].second) continue;
                    ans += S[i] * P[i][j] * P[j][l] * P[l][r] * E[r];
                }
            }
        }
    return ans;
}

#ifndef SOLUTION_NO_MAIN
int main() {
    int n, m, cx, cy;
    cin >> n >> m >> cx >> cy;
    cout << solve(n, m, cx, cy) << '\n';
    return 0;
}
#endif
