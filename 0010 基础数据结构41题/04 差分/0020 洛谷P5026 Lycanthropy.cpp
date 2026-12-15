#include <iostream>
using namespace std;

// 洛谷-P5026 Lycanthropy（狼人）
// 应用：二阶差分
// 差分本质即离散意义上的导数，导数可以二阶导，差分也可以二阶差

// 我们逆向推一下
// 通过对原数组差分，我们能得到每格水的差
// 而对每个水的差再次差分，即可得到每格水 上升/下降趋势 的变化度

const int OFFSET = 30005;          // 偏移量，防止下标为负()
const int MAXN = 1000005;          // 湖泊最大宽度
int diff[OFFSET * 2 + MAXN + 5];   // 差分数组

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    while (n--) {
        int v, x;
        cin >> v >> x;
        x += OFFSET;               // 给入水点加上偏移量

        // 四个等差数列段对应的差分修改
        diff[x - 3 * v + 1]++;      // 由水平转为上升，+1 
        diff[x - 2 * v + 1] -= 2;   // 由上升转为下降，-2
        diff[x + 1] += 2;           // 由下降转为上升，+2
        // 注意开始上升的是x+1的格子
        diff[x + 2 * v + 1] -= 2;   // 由上升转为下降，-2
        diff[x + 3 * v + 1]++;      // 由下降转为水平，+2
    }
    // 本题给的原始数组是二阶差分数组
    // 两次前缀和还原，即可得到原数组(水位数组)
    for (int i = 1; i <= m + OFFSET; i++) {
        diff[i] += diff[i - 1];
    }
    for (int i = 1; i <= m + OFFSET; i++) {
        diff[i] += diff[i - 1];
    }

    // 输出正式位置 1~m 的水位
    for (int i = 1; i <= m; i++) {
        cout << diff[i + OFFSET] << (i == m ? '\n' : ' ');
    }

    return 0;
}