#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

// 洛谷-P3406 海底高铁
// 应用: 差分统计区间访问次数
// 特性体现: 记录每一段铁路被经过了多少次。利用差分数组统计经过次数，再对比"单次买票"和"买卡+单词折扣"哪个更划算
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> p(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> p[i];
    }
    // 开一个数组p存路线，此数组也可优化掉，保留是为了方便代码写起来不复杂

    vector<long long> d(n + 1, 0);
    for (int i = 1; i < m; i++) {
        int l = p[i];
        int r = p[i + 1];
        if (l > r) swap(l, r);
        // swap可以将两个同类型变量内的数据反转，定义在algorithm中
        d[l] += 1;
        d[r] -= 1;
    }
    // 令左端点++，右端点--，形成差分数组

    vector<long long> cnt(n + 1, 0);
    // 开个cnt数组，通过对差分数组的逆运算来还原各个站点被经过多少次
    // 因为cnt为后续乘法中的因子，所以开long long会更保险
    for (int i = 1; i < n; i++) {
        cnt[i] = cnt[i - 1] + d[i];
    }

    long long ans = 0;
    for (int i = 1; i < n; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        long long Costa = a * cnt[i];
        long long Costb = c + b * cnt[i];
        ans += min(Costa, Costb);
    }
    cout << ans << '\n';
    return 0;
}