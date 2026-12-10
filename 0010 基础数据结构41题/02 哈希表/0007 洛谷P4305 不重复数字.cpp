#include<iostream>
#include<unordered_map>
using namespace std;

// 洛谷-P4305 不重复数字
// 应用: 判断数组中是否存在重复元素
// 特征体现: 直接利用哈希表的O(1)查找特性。遍历数组，如果当前数字不在哈希表中，就加入;
// 这题用 unordered_set 可以轻松秒杀
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int T;
	cin >> T;
	while (T--) {
		int n;
		cin >> n;
		unordered_map<int> seen;

		for (int i = 0;i < n;i++) {
			int x;
			cin >> x;

			if (seen.find(x) == seen.end()) {
				cout << x << " ";
				seen.insert(x);
			}
		}
		cout << '\n';
	}
	return 0;
}