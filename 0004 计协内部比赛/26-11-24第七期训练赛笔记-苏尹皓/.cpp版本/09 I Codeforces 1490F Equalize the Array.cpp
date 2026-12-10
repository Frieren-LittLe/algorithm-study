// 先统计每个数字出现次数，得到频率列表
// 然后枚举频率列表中每个出现过的频率值作为目标C
// 对每个C计算"把左侧频率不足C的全部删掉 + 把右侧频率超过C的多余部分删掉"
// 最后取所有候选C中代价最小的那个
#include<iostream>
#include<map>
#include<vector>
#include<algorithm>
using namespace std;

void solve() {
	int n;
	cin >> n;

	map<int, int> freq;
	// 统计每个数字的出现频率
	for (int i = 0;i < n;i++) {
		int x;
		cin >> x;
		freq[x]++;
	}
	// 把频率收集成列表
	vector<int> v;
	for (map<int, int>::iterator it = freq.begin();it != freq.end();it++) {
		// 设立一个类型为 map<int,int>::iterator 的迭代器变量it,初始位置为freq.begin()，不断+1截止在freq.end()  
		// 迭代器不能用<比较，只能用 == 和 != 
		v.push_back(it->second);
		// (it->second)的含义为:取出迭代器it当前所指元素的第二个成员(即map的value，也就是"出现次数")
	}
	sort(v.begin(), v.end());

	int m = (int)v.size();

	vector<long long> pref(m + 1, 0);

	for (int i = 0;i < m;i++) {
		pref[i + 1] = pref[i] + v[i];
		// 构建前缀和数组pref，让pref[k]等与v的前k个元素之和，即pref[k] = v[0]+v[1]+ ... + v[k-1]
	}

	long long ans = (long long)1e18;

	for (int i = 0;i < m;i++) {
		long long C = v[i];
		long long leftCost = pref[i];
		long long rightCost = (pref[m] - pref[i]) - C * (long long)(m - i);
		long long totalCost = leftCost + rightCost;
		if (totalCost < ans) {
			ans = totalCost;
		}
	}
	cout << ans << "\n";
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