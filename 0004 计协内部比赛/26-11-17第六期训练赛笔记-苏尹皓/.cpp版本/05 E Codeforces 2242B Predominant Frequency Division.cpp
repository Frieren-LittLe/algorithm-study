#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
// 本题答案的核心判断为:
// 每一个使得条件一存在的分界点是否其右方有另一分界点使得条件二成立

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
	// 以下步骤中我们运用集合论里面的"二元划分+补集思想"减少内存和时间消耗
	// 例:既然数组中仅有1，2，3三个数字，不妨把除1以外的其它数看作一整体x,则我们需要满足x <= U/2，U指的为第一段的全集(所有数字)
	// 为了符合计算机习惯，我们将x <= U/2 写成2x <= U
	 
	
	// 第一段要求大于1的元素（即2和3）个数不超过1的个数 (向下取整)
	// 用前缀和p1[i]记录前i个数中大于1的元素个数，则第一段合法的充要条件为2p1[L] <= L

	// 第二段要求大于2元素（即3）个数不超过1和2的个数  (向下取整)
	// 用前缀和p2[i]记录前i个数中大于2的元素个数，则第二段合法的充要条件为2(p2[R] - p2[L]) <= R - L
	
	// 分离变量：把含 l、r 两个变量的不等式，拆成只与单个下标有关的函数比较 S[r] >= S[l]，将时间复杂度由O(n^2)降维成O(n)
	// 把只含r的项移到左边，只含l的项移到右边:
	// R - 2*p2[R] >= L - 2*p2[L]
	
	// 令辅助数组S[i] = i - 2p2[i],上述不等式直接化简为S[r] >= S[l]
	for (int i = 1;i <= n;i++) {
		p1[i] = p1[i - 1] + (a[i] > 1 ? 1 : 0);
		p2[i] = p2[i - 1] + (a[i] > 2 ? 1 : 0);
		S[i] = i - 2 * p2[i];
	}

	// 问题转化为: 是否存在一对下标1 <= L < R <= n-1 同时满足
	// 1， 2 * p[L] <= l 
	// 2， S[R] >= S[L]


	vector<int> suf_max;
	// 预处理r in [2,n-1]范围内S[r]的后缀最大值(留出第 n 位给第3段)
	// 用数组suf_max来存，其中suf有"后缀"之意
	suf_max = S;
	for (int i = n - 2;i >= 2;i--) {
		// r的范围为[2,n-2]
		suf_max[i] = max(suf_max[i + 1], S[i]);
	}
	// 枚举第一段的右端点l (1 <= L <= n-2)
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