#include <iostream>
#include <unordered_map>
using namespace std;

// 洛谷-P3513 寄包柜
// 应用: 题目通常有大量操作(存入，查询)，且数据范围很大(比如操作达到10^5,柜子编号极大)
// 特征体现: 这是稀疏数据的典型应用。
//           开一个巨大的二维数组会直接爆内存，而用哈希表(unordered_map)只存储真正被操作过的格子，极大地节省了空间
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    unordered_map<int, unordered_map<int, int>> box;

    while (q--) {
        int op, i, j, k;
        cin >> op;
        if (op == 1) {
            cin >> i >> j >> k;
            box[i][j] = k;
        }
        else {
            cin >> i >> j;
            if (box.count(i) && box[i].count(j)) {
                // &&左侧先判断外层容器的键(i)是否存在，确认存在后，右侧才能安全访问该键对应的内层容器的键(j)
                // 呈现出"先外后内，层层递进"的层级关系
                cout << box[i][j] << "\n";
            }
            else {
                cout << 0 << "\n";
            }
        }
    }
    return 0;
}