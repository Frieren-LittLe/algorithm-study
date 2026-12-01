#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
// 本题答案的核心判断逻辑为:
// 每一个条件一存在的点是否其右方有另一点使得条件二成立

// 设划分两个分割点L和R (满足1 <= L < R <= n-1)，将数组分为三段:
// 第一段:[1 , L]，第二段[L+1 , R], 第三段[R+1,n]

void solve() {
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1;i <= n;i++) {
		cin >> a[i];
	}
	vector<int>p1(n + 1, 0), p2(n + 1, 0), S(n + 1, 0);
	// 第一段要求大于1的元素（即2和3）个数不超过L/2 (向下取整)
	// 用前缀和p1[i]记录前i个数中大于1的元素个数，则第一段合法的充要条件为2p1[L] <= L

	// 第二段要求大于2元素（即3）个数不超过(r-l)/2  (向下取整)
	// 用前缀和p2[i]记录前i个数中大于2的元素个数，则第二段合法的充要条件为2(p2[r] - p2[l]) <= r - l
	// 把只含r的项移到左边，只含l的项移到右边:
	// r - 2*p2[r] >= l - 2*p2[l]
	// 令辅助数组S[i] = i - 2p2[i],上述不等式直接化简为S[r] >= S[l]
	for (int i = 1;i <= n;i++) {
		p1[i] = p1[i - 1] + (a[i] > 1 ? 1 : 0);
		p2[i] = p2[i - 1] + (a[i] > 2 ? 1 : 0);
		S[i] = i - 2 * p2[i];
	}

	// 问题转化为: 是否存在一对下标1 <= L < R <= n-1 同时满足
	// 1， 2 * p[L] <= l
	// 2， S[R] >= S[L]


	vector<int> suf_max(n + 1, -1e9);
	// 预处理r in [2,n-1]范围内S[r]的后缀最大值(留出第 n 位给第3段)
	// 用数组suf_max来存，其中suf有"后缀"之意
	suf_max[n - 1] = S[n - 1];
	for (int i = n - 2;i >= 2;i--) {
		// r的范围为[2,n-2]
		suf_max[i] = max(suf_max[i + 1], S[i]);
	}
	// 枚举第一段的右端点l (1 <= l <= n-2)
	for (int l = 1;l <= n - 2;l++) {
		// 第一段合法，且存在 r >= l + 1使得第二段合法
		if (2 * p1[l] <= l && suf_max[l + 1] >= S[l]) {
			cout << "YES\n";
			return;
		}
	}
	cout << "NO\n";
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