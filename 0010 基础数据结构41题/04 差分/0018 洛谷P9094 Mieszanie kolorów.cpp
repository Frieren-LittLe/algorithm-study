#include<iostream>
#include<vector>
using namespace std;

// 洛谷-P9094 Mieszanie kolorów（混合颜色）
// 应用：结合差分思想进行颜色/状态统计
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n, m;
	cin >> n >> m;
	// 本题我们开三个差分数组用于统计被该颜色所染过的区间
	vector<int> y(n + 1, 0);
	vector<int> b(n + 1, 0);
	vector<int> r(n + 1, 0);

	// 先把差分的数据统计
	for (int i = 0;i < m;i++) {
		int L, R, op;
		cin >> L >> R >> op;
		if (op == 1) {
			y[L]++;
			if (R < n) y[R + 1]--;
		}
		else if (op == 2) {
			b[L]++;
			if (R < n) b[R + 1]--;
		}
		else {
			r[L]++;
			if (R < n) r[R + 1]--;
		}
	}

	// 再利用前缀和把差分数组转换为普通数组
	for (int i = 1;i <= n;i++) {
		y[i] += y[i - 1];
		b[i] += b[i - 1];
		r[i] += r[i - 1];
	}


	int ans = 0;

	for (int i = 1;i <= n;i++) {
		if (y[i] > 0 && r[i] == 0 && b[i] > 0) {
			// 红色为0，蓝色和黄色都大于0时，该区块为绿色
			ans++;
		}
	}

	cout << ans << '\n';

	return 0;
}