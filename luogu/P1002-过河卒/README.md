# 洛谷 P1002 过河卒：一种不用棋盘的全新思路

洛谷 P1002：棋盘上有一匹马，卒从 $(0,0)$ 走到 $(n,m)$，只能向右或向上，马所在的格子和它一步能跳到的 8 个格子不能走。标准做法是二维 DP，逐格累加，复杂度 $O(nm)$。

这道题 $n,m\le 20$，DP 当然够用。但马只封锁 9 个格子，棋盘上其余格子对这 9 个点没有任何影响。于是我换了个问法：能不能不碰棋盘，让答案只依赖这 9 个点的位置？

可以。最后的程序不访问任何格子，最多只算 41 个组合数，耗时与棋盘面积无关。把原稿里的冗余去掉之后，$n=m=20$ 时比标准 DP 快 2.7 倍，$n=m=30$ 时快 3.8 倍。

![图1](图/fig1_board.png)

*图 1：棋盘与 9 个控制点。*

## 一、两个公式

从 $(0,0)$ 到 $(a,b)$，一共 $a+b$ 步，其中 $a$ 步向右。把每一步看成一个位置，选出 $a$ 个放"向右"：

$$
\binom{a+b}{a}.
$$

程序里用乘法递推，每一步都整除：

$$
\binom{a+b}{a}=\binom{a+b-1}{a-1}\cdot\frac{a+b}{a}.
$$

如果路径依次经过 $q_1\le q_2\le\cdots\le q_t$（两个坐标都不减），把起点记作 $q_0$、终点记作 $q_{t+1}$，各段互不影响：

$$
N(S)=C(q_1)\,C(q_2-q_1)\cdots C\big((n,m)-q_t\big),
\qquad C(\Delta x,\Delta y)=\binom{\Delta x+\Delta y}{\Delta x}.
$$

若两点不可比——一个在另一个的右上方——同时经过它们的单调路径不存在，$N(S)=0$。

## 二、逐层加减

设 $P$ 是棋盘内的控制点集合。对 $q\in P$，记 $A_q$ 为经过 $q$ 的路径。要求的是一条都不经过的路径数。直接数很难，但可以按"经过哪些点"逐层加减：

$$
\text{ans}=\sum_{S\subseteq P}(-1)^{|S|}\,N(S).
$$

先扣掉经过每个点的，再把同时经过两个点的加回来，再扣掉三个点的，依此类推。因为 $N(S)$ 有上一节的乘积公式，问题就变成了枚举子集、算乘积、带符号求和。

## 三、只算到四阶

9 个控制点的相对坐标是 $(0,0)$ 和 $(\pm1,\pm2)$、$(\pm2,\pm1)$。按"两个坐标都不减"定义偏序，一条路径能同时穿过一组点，当且仅当这组点构成一条链。

![图3](图/fig3_poset.png)

*图 3：9 个控制点的偏序关系。橙色是一条长度为 4 的链。*

这 9 个点的最长链恰好是 4。按 $x$ 分组即可看出：

- 若取了 $x=-2$ 这一组的两个点，$y$ 从 $-1$ 升到 $1$。之后能在 $(-1,2)$、$(1,2)$、$(2,1)$ 中继续取，最多再取两个，共 4 个；
- 若取了 $x=-1$ 或 $x=1$ 这一组的两个点，$y$ 从 $-2$ 升到 $2$。取 $x=-1$ 时之前没有 $y\le-2$ 的点可接；取 $x=1$ 时之前至多接一个 $(-1,-2)$。之后只能在 $(-1,2)$、$(1,2)$ 中取一个，所以两种情况都至多 3 个；
- 若每组至多取一个点，$y$ 必须在 $x$ 递增时不减。取得最多的一种是 $(-1,-2)\le(0,0)\le(1,2)$，共 3 个。

上界是紧的：

$$
(-2,-1)\le(-2,1)\le(-1,2)\le(1,2).
$$

所以任意 5 个控制点里必有两个不可比，5 阶及以上的项恒为 0。只需要算到四阶，而且是精确的。四阶项也确实会出现：$n=m=20$、马在 $(10,10)$ 时，它贡献了答案的约 11%。

## 四、原稿

把公式直译，就是四层循环。核心代码如下（三阶、四阶只是多一层循环，结构相同）：

```cpp
// n, m：终点坐标；p[9]：9 个控制点
long long full_condition(int m, int n) {
    long long ans = 1;
    for (int i = 1; i <= m; i++) ans = ans * (n + i) / i;
    return ans;
}

long long repeat1(int x, int y) {
    return full_condition(x, y) * full_condition(n - x, m - y);
}

long long repeat2(int ax, int ay, int bx, int by) {
    if (ax > bx || ay > by) return 0;
    return full_condition(ax, ay) * full_condition(bx - ax, by - ay)
         * full_condition(n - bx, m - by);
}

void num_1(long long &ans) {
    for (int i = 0; i < 9; i++) {
        if (p[i][0] < 0 || p[i][0] > n || p[i][1] < 0 || p[i][1] > m) continue;
        ans -= repeat1(p[i][0], p[i][1]);
    }
}

void num_2(long long &ans) {
    for (int i = 0; i < 9; i++) {
        if (p[i][0] < 0 || p[i][0] > n || p[i][1] < 0 || p[i][1] > m) continue;
        for (int j = 0; j < 9; j++) {
            if (i == j) continue;
            if (p[j][0] < 0 || p[j][0] > n || p[j][1] < 0 || p[j][1] > m) continue;
            ans += repeat2(p[i][0], p[i][1], p[j][0], p[j][1]);
        }
    }
}
```

原稿每次调用要算 159 个组合数，其中不同的只有 41 个；四层循环跑了 3600 多个元组，真正构成链的只有 49 条。剩下的都是重复计算和空转。

## 五、优化后

去掉这两处浪费：先把三类二项式（起点到点、点到终点、点到点）建表，再只按排好序的顺序枚举链。

```cpp
// C(a, b) = binom(a+b, a)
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
```

排序之后 $x$ 天然不减，所以可比性只需检查 $y$；`P[i][j]` 为 0 表示两点不可比。

完整代码：[原稿](代码/原稿.cpp)、[优化版](代码/优化版.cpp)。

## 六、实测

| 版本 | $n=m=20$ | $n=m=30$ |
|---|---|---|
| 原稿 | 10.70 µs | 12.18 µs |
| 优化后 | 0.43 µs | 0.56 µs |
| 网格 DP | 1.15 µs | 2.11 µs |

![图5](图/fig5_short.png)

*图 5：$n=m=20$ 时的对比。*

$n=m=20$ 时 0.43 µs，是原稿的 1/25。把棋盘放大到 $10^6$，DP 需要 $10^{12}$ 个格子，而同一套算法换成大整数后仍然只要约 0.2 秒。

## 七、数值边界

`long long` 能覆盖到 $n=m=30$。$n=m=31$ 时溢出的是中间的乘法，不是最终答案；要更大的棋盘，换 `__int128`（可到 $n=m=62$）或大整数库即可。

## 八、最后

这道题让我最满意的不是速度，而是结构：马走日的几何，决定了控制点的最长链只有 4，从而决定了只需要算到四阶。换一种棋子，这个数字会变，方法不变。

如果这个思路对你有用，欢迎在评论区交流。
