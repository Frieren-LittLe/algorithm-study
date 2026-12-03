#include<iostream>
#include<vector>
#include<set> 
using namespace std;
// 视占同一颜色的格子为一个集合
// 则若该集合为"陌生集合",则只要消耗一次代价
// 若该集合不为"陌生集合",则需要消耗两次代价(一个全集刚好可以拆成两个互补陌生集合)

// 为了减小消耗的代价，最终得到的颜色是网格里面见过的颜色之一
void solve() {
	int n, m;
	cin >> n >> m;
	vector<vector<int>> a(n, vector<int>(m));
	// 读入数组
	set<int> seen;
	set<int> lian;
	// 设立一个集合seen记录存在的颜色
	// 设立一个集合lian记录不为"陌生集合"的颜色
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < m;j++) {
			cin >> a[i][j];
			seen.insert(a[i][j]);
			// cnt1记录消耗一次代价的"陌生集合"的数目
			// cnt2记录消耗两次代价的"非陌生集合"的数目
			// 则seen的大小可视作全集，cnt1 + cnt2 = seen.size() 
		}
	}
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < m;j++) {
			if (i > 0 && a[i][j] == a[i - 1][j]) {
				// 判断右方一格是否等于左方一格时要忽略掉第一列，防止越界
				lian.insert(a[i][j]);
				// lian的大小可看作cnt2 
			}
			if (j > 0 && a[i][j] == a[i][j - 1]) {
				// 判断下方一格是否等于上方一格时要忽略掉第一行，防止越界
				lian.insert(a[i][j]);
			}
		}
	}
	int cnt1 = seen.size() - lian.size();
	int cnt2 = lian.size();
	if (cnt2 == 0) {
		cout << cnt1 - 1 << '\n';
	}
	else {
		cout << cnt1 + 2 * (cnt2 - 1) << '\n';
	}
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