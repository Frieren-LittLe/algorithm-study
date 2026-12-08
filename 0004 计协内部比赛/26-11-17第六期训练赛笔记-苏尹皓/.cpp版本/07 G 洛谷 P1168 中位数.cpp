#include<iostream>
#include<queue>
using namespace std;
// 可以先看【对顶堆.pdf】加助理解

// 本题可以当作一道【对顶堆】的模板题来解
// 【对顶堆】是用一个维护较小元素的大根堆和一个维护较大元素的小根堆"顶对顶"衔接而成的数据结构
// 通过动态平横两堆大小，实现以O(log N)插入并在O(1)时间内实时查询动态序列的中位数或第k大/小值
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;
	// 实现对顶堆要先设置一个大根堆和一个小根堆
	priority_queue<int> DA;
	priority_queue<int, vector<int>, greater<int>> Xiao;

	for (int i = 1;i <= n;i++) {
		int x;
		cin >> x;
		if (DA.empty() || x <= DA.top()) {
			DA.push(x);
		}
		// 先将第一个元素存入大根堆中
		// 此后将新填入的数据和大根堆的堆顶数据进行比较，比DA.top()等于或小于的就放入大根堆中，比DA.top()大的就放入小根堆中
		else {
			Xiao.push(x);
		}
		// 平衡大根堆和小根堆元素的数量
		// 由于题中只有奇数轮才会输出，此时输出的刚好为中间那个数，不用额外运算
		// 我们让大根堆在输出时维持刚好比小根堆多1的情况
		// 这样的话，中位数就会出现在大根堆的堆顶

		// 当大根堆的数据数目超过小根堆多一位时，就从大根堆的堆顶挖一个数据到小根堆,该数据会被自动排在小根堆堆顶
		// 当小根堆的数据数目超过大根堆时，就从小根堆的堆顶挖一个数据到大根堆，该数据会被自动排在大根堆堆顶
		// 这样就实现了堆首的相连，小根堆内的数据可以下沉到大根堆，大根堆内的数据可以上浮到小根堆
		if (DA.size() > Xiao.size() + 1) {
			// 此处不可以写成 DA.size() - Xiao.size() > 1
			// 因为所有STL容器的.size()返回的都是无符号整数,无符号数不能存负数
			// 一旦小数减大数就会发生下溢(回绕)，直接变成一个极大的正数
			Xiao.push(DA.top());
			DA.pop();
		}
		else if (Xiao.size() > DA.size()) {
			DA.push(Xiao.top());
			Xiao.pop();
		}
		if (i % 2 == 1) {
			cout << DA.top() << endl;
		}
	}
	return 0;
}