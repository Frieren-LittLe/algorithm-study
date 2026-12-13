// 差分同样不是一种数据结构，而是一种预处理思想
// 差分是前缀和的逆运算。如果说前缀和是"把前面的数累加"，那么差分就是"只记录当前数与前一个数的差值"
// 定义: 对于原数组A,它的差分数组D满足D[i] = A[i] - A[i-1](通常D[i]=A[i])
// 核心特征:
// 1.极速的区间修改 (O(1)时间复杂度)
	//	- 差分数组只需要修改左右端点，就可以使原数组区间[l,r]内的所有元素都加上V		
// 2.通过前缀和还原原数组 (O(N)时间)
	//  - 当完成所有区间修改后，只需要对差分数组D求一次前缀和，就能得到最终修改后的原数组A 
// 3.常与哈希表/数组结合处理"离散化"
	//  - 如果数据范围极大，但操作次数很少，可以把区间端点存下来，排序去重后映射到较小的下表上，再用差分数组
// 4.配合二维容斥(二维差分)
	// - 二维差分通过修改4个角影响一个矩形区域，利用容斥原理快速求出子矩阵的修改量

// 洛谷-P2367 语文成绩
// 应用: 一维差分模板
// 特性体现: 多次对某个区间端点l,r加上某个分数V，最后d[l]+=V,d[r+1]-=V,输出所有人最终的分数

#include<iostream>
#include<algorithm>
#include<climits>
using namespace std;

const int N = 5e6 + 5;
int a[N], d[N];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, p;
	cin >> n >> p;

	for (int i = 1;i <= n;i++) {
		cin >> a[i];
		d[i] = a[i] - a[i - 1];
	}

	for (int i = 0;i < p;i++) {
		int x, y, z;
		cin >> x >> y >> z;
		d[x] += z;
		d[y + 1] -= z;
	}

	int ans = INT_MAX;

	for (int i = 1;i <= n;i++) {
		a[i] = a[i - 1] + d[i];
		ans = min(ans, a[i]);
	}

	cout << ans << endl;
	return 0;

}