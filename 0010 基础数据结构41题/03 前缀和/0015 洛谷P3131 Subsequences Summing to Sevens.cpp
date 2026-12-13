#include<iostream>
#include<cstring>	// memset定义在<cstring>中
using namespace std;

const int N = 50010;

// 洛谷-P3131 Subsequences Summing to Seven S
// 对应内容: 前缀和优化枚举
// 特性体现: 求一段区间和能被 7 整除的最长长度，利用同余定理:
//			 如果两个前缀和 %7 的余数相同，那么这两个和之间的区间必定能被7整除
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n;
	cin >> n;

	int first[7];
	memset(first, -1, sizeof(first));
	// 键值反转: first[i] 表示前缀和余数 i 第一次出现的位置
	// 初始化-1，表示尚未出现
	
	first[0] = 0;
	// 第一次出现的位置可以认为是0
	// 前缀和余数为0的情况对应着数组开头到当前位置的区间和为 7 的倍数
	
	int sum = 0;	// 当前前缀和(对 7 取模后的值) 
	int ans = 0;

	for (int i = 1;i <= n;i++) {
		int x;
		cin > x;

		sum = (sum + x) % 7;	// 更新前缀和余数

		if (first[sum] == -1) {
			first[sum] = i;		// 这个余数第一次出现，记录位置
		}
		else {
			ans = max(ans, i - first[sum]);
		}
	}
	cout << ans << '\n';
	return 0;
}