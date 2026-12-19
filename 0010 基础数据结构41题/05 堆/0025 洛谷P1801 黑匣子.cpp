#include <iostream>
#include <vector>
#include <queue>
#include <functional>
using namespace std;

// 洛谷-P1801黑匣子
// 对应内容: 对顶堆模拟
// 特性体现: 堆顶堆(双堆)入门。用一个大根堆和一个小根堆，通过互相倒腾元素，动态维护第k小的数
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<int> a(m + 1), u(n + 1);
    for (int i = 1; i <= m; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> u[i];

    priority_queue<int> A; // 大根堆
    priority_queue<int, vector<int>, greater<int>> B; // 小根堆，堆顶用于存放第i小的元素

    int pos = 1;
    // 计数器pos: 每次元素数量达到 get设置的值 时就会触发

    for (int i = 1; i <= n; i++) {
        // 有n次get，所以i最终为n，也会有n次输出
        for (int j = pos; j <= u[i]; j++) {
            // 不断吞入ADD带来的元素，直到碰倒u[i](当前判定GET的值),注意u内部的是i
            A.push(a[j]);
            if ((int)A.size() == i) {
                // 当A中的元素数目为此时的i值，则其堆顶就是black box里的数的按从小到大的顺序排序后的第i个元素，将其移入小根堆
                B.push(A.top());
                A.pop();
            }
        }
        pos = u[i] + 1;
        cout << B.top() << '\n';
        // 输出当前i值时小根堆的堆顶
        // 因为i+1了，用来存前i-1个元素的大根堆变大一格，此时把小根堆堆顶放回大根堆
        A.push(B.top());
        B.pop();
    }
    return 0;
}