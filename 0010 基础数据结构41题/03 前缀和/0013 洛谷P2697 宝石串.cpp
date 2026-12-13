#include<iostream>
#include<string>
#include<unordered_map>
using namespace std;
// 本题和【26计协第一次训练赛】的第9题 CF873B 本质同一道题的不同包装

// 洛谷-P2697 宝石串
// 对应内容: 利用前缀和思想
// 特性体现: 这题不是求数字和，而是将两种宝石(红和蓝)分别赋值为1和-1，然后求前缀和。
//			 利用前缀和相等来判断一段区间内两种宝石数量相等。这是前缀和思想的巧妙转化。

int main() {
	string s;
	cin >> s;
	unordered_map<int, int> pos;
	// 本题运用了键值反转的思想，用value表示位置，用key表示当前位置的前缀和值
	// map中负数也是可以作为key的，数组中下标则只能为正数，使用map更方便

	// 如果key存的是下标，那查"这个sum之前出现过吗"就得遍历整个map找value等于sum的项 -- O(n)
	// 反过来，把sum当key，查"之前出现过吗"就是一次pos.count(sum)或pos.find(sum)，平均O(1)
	pos[0] = 0;
	// 记录出发点0,初始值为0
	int sum = 0;
	int ans = 0;
	for (int i = 1;i <= s.size();i++) {
		sum += (s[i - 1] == 'G' ? 1 : -1);
		// G记+1，R记-1
		if (!pos.count(sum)) pos[sum] = i;
		// 这个前缀和之前没有出现过-记录当前位置i
		else ans = max(ans, i - pos[sum]);
		// 这个前缀和以前出现过!
		// 说明从 pos[sum] 到 i 这一段，前缀和从同一个值又变回同一个值
		// 即这段区间和 = 0 -- G和R数量相等，是一段稳定的宝石串
		// 长度 = 当前下标 i - 首次出现位置 pos[sum],取最大值更新答案
	}
	cout << ans;
	return 0;
}