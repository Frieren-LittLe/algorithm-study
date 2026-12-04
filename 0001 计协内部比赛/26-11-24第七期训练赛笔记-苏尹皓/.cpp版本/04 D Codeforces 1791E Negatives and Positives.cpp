#include<iostream>
#include<vector>
#include<algorithm>
#include<cmath>
using namespace std;
// 本题为一道典型的"操作不变量(奇偶性守恒)"类型题
// 相邻取反只会出现两种结果:
// 1: 对一正一负操作，相当于把符号向左或向右移动一格，因为不限制操作次数，可以把负号挪到数组里的任意位置
// 2: 对两个负数操作会同时消掉2个负号，对两个正数操作会多出两个负号

// 这就锁死了一个核心不变量:不管怎么操作，数组里负数的个数的"奇偶性"永远不会变(每次变化量只能是+2,-2或0)
// 由此直接导出贪心结论:
// 负数个数为偶数:把它们两两挪到一起全部抵消，所有数都变成正数，最大和就是所有数的绝对值之和
// 负数个数为奇数:抵消到最后必定会剩下一个消不掉的负号。既然负号可以随便挪，就把它挪到绝对值最小的那个数上
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin >> t;

	while (t--) {
		int n;
		cin >> n;
		long long sum = 0;
		int cntf = 0;
		int mi = 1e9;
		for (int i = 0;i < n;i++) {
			int x;
			cin >> x;
			mi = min(mi, abs(x));
			sum += abs(x);
			if (x < 0) {
				cntf++;
			}
		}
		if (cntf % 2 == 0) {
			cout << sum << '\n';
		}
		if (cntf % 2 == 1) {
			cout << sum - 2 * mi << '\n';
		}
	}
	return 0;
}