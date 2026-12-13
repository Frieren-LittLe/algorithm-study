#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

// 洛谷- 5638 光骓者的荣耀
// 对应内容: 前缀和优化区间查询
// 特征体现: 通常是将问题转化为寻找一段长度为 K 的区间最大值，利用前缀和在O(N)时间内枚举所欲可能的区间和，从而找到最值
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n, k;
	cin >> n >> k;

	vector<long long> pre(n, 0);
	// 先建立一个前缀和数组，统计前缀和

	for (int i = 1;i < n;i++) {
		// 仅有n-1条道路，输入n-1次即可
		long long dist;
		cin >> dist;
		pre[i] = pre[i - 1] + dist;
	}
	long long max_save = 0;

	for (int i = 0;i + k < n;i++) {
		long long save = pre[i + k] - pre[i];
		max_save = max(max_save, save);
		// 运用前缀和的逆运算，通过滑动窗口来得出 长度为k的区间 的最大值
	}
	if (k >= n - 1) {
		cout << 0 << '\n';
		// 如果k大于等于n-1，直接飞完全称，花费0
	}
	else {
		cout << pre[n - 1] - max_save << '\n';
	}
	return 0;
}