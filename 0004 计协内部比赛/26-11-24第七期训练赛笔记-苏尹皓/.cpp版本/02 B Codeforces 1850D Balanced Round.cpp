// 本题已在【STL混战】中做过题解
#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
// 计算我们要删除的最少题数，等同于计算我们要保留的最多题数，再用总题数减去保留的最多题数
void solve() {
	// 将整个数组排好序，再从头遍历到尾，一旦相连的两个数差值超过k，则左右两端不可能成为一段连续的区间
	// 这样解该题相当于我们求出有序数列中相邻元素不超过k的最长子区间，用打擂台法筛出最长的区间
	int n, k;
	cin >> n >> k;
	vector<int> a(n);
	for (int i = 0;i < n;i++) {
		cin >> a[i];
	}
	sort(a.begin(), a.end());
	int cnt = 1;
	int ans = 0;
	for (int i = 0;i < n - 1;i++) {
		if (a[i + 1] - a[i] <= k) {
			cnt++;
		}
		else {
			ans = max(ans, cnt);
			cnt = 1;
		}
	}
	ans = max(ans, cnt);
	// 不要忘记循环截止之后仍然需要进行一次比较，判断最后一个区间是否为可以保留最多元素的区间
	cout << n - ans << endl;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}