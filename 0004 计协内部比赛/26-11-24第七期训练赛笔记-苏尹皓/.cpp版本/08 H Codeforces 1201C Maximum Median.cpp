// 中位数只取决于排序后下标n/2的元素，排序后只需关心中位数及右侧，增值左侧元素明显浪费操作
// 如果中位数能达到x,那么一定也能达到比x 更小的任何值
// (这种"可行 -> 更小也可行"的单调性，是二分答案的前提)
// 答案具有单调性，可以二分答案
// 于是把"求最大中位数"转化为"判定中位数能否达到 x"，再二分x

#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
using  ll = long long;
// "using 别名 = 原名" 作用同 "typedf 原名 别名"作用相同

// #define 是编译前的纯文本替换（不认识类型，无脑换字符串）
// typedef 和 using 都是编译层面的类型别名(认识类型，遵守作用域)

// 例如 using ll = long long; 后，在函数内写int ll = 3; 合法（变量遮蔽了类型别名）
// 而换成 #define ll long long 后同样的代码会被替换成int long long = 3，直接语法错误

ll n, k;
vector<ll> a;	// 存储原数组，排序后使用

bool check(ll x) {
	ll ops = 0;						// 累计需要的操作次数
	for (int i = n / 2;i < n;i++) { // 只遍历中位数及其右侧元素(左侧不影响中位数)
		// 本题题目保证 n 为奇数,所以 n / 2 (0-indexed)正好是正中间那个元素
		if (a[i] < x) {
			ops += x - a[i];		// 把a[i]补齐到x需要 x - a[i] 次操作
		}
		else {
			break;					// 数组已排序，后面元素都 >= x，无需继续补
		}
		if (ops > k)return false;	// 操作数已过限, x 不可行
	}
	return ops <= k;				// 总操作数不超过 k 则 x 可行
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	a.resize(n);

	cin >> n >> k;
	for (int i = 0;i < n;i++)cin >> a[i];

	sort(a.begin(), a.end());

	ll l = a[n / 2];
	ll r = a[n / 2] + k;

	ll ans = 0;

	while (l <= r) {
		ll mid = l + (r - l) / 2;
		if (check(mid)) {
			ans = mid;
			l = mid + 1;
		}
		else {
			r = mid - 1;
		}
	}
	cout << ans << '\n';
	return 0;
}