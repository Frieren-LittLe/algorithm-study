// 本题已在【基础算法46题】中做过详细题解
// 并有【二维差分.pdf】手写笔记辅助深入了解
#include<iostream>
#include<vector>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	vector<vector<int>> d(n + 2, vector<int>(n + 2, 0));
	// 本题只要开一个数组即可，该数组会不断地更新状态
	for (int i = 0;i < m;i++) {
		int x1, y1, x2, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		// 注意输入顺序
		d[x1][y1]++;
		d[x1][y2 + 1]--;
		d[x2 + 1][y1]--;
		d[x2 + 1][y2 + 1]++;
	}
	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= n;j++) {
			d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
			cout << d[i][j] << " ";
		}
		cout << '\n';
	}
	return 0;
}