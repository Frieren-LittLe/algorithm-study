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
    priority_queue<int, vector<int>, greater<int>> B; // 小根堆

    int pos = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = pos; j <= u[i]; j++) {
            A.push(a[j]);
            if ((int)A.size() == i) {
                B.push(A.top());
                A.pop();
            }
        }
        pos = u[i] + 1;
        cout << B.top() << '\n';
        A.push(B.top());
        B.pop();
    }
    return 0;
}