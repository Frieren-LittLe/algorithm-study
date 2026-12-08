#include<iostream>
using namespace std;
int n = 0;
// 乍一看，本题类似一道二分题，可仔细观察才发现，本题要求输出所有i的情况，明显无法用二分法来做
// 仔细观察题意，左边的糖霜可以被刮到右边去，填补右边的低洼，不能反向向左流
// 左高右低时:左边多余的糖霜能补给右边，把这一段整体拉平到平均高度
// 因此，前i格能推平的最大高度，受限于它所有前缀1 ~ j的平均高度下界:每扫到一个新位置，
// 用真实前缀和算出当前均值sum / i,和历史最低瓶颈取min即可

void solve() {
    cin >> n;
    long long sum = 0;
    long long ans = 1e9 + 1;
    for (int i = 1;i <= n;i++) {
        long long x;
        cin >> x;
        sum += x;
        long long cnt = sum / i;
        if (cnt < ans) ans = cnt;
        cout << ans << " ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

// 本题的"单向流动"为【前缀/后缀思维】的强信号，"逐个输出"是【增量递推 / 前后缀分解】的强信号