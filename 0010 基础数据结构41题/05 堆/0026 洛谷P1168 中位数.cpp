#include<iostream>
#include<queue>
using namespace std;

// 洛谷-P1168 中位数
// 对应内容: 对顶堆求中位数
// 特性体现: 对顶堆的典型应用。大根堆存左半部分（较小的一半数），小根堆存右半部分（较大的一半数）
//			 始终保持两堆元素个数平衡，堆顶就是中位数。


// 本题在【计协第六次训练赛】中已有详细讲解
// 可看【对顶堆.pdf】加深理解
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;
	priority_queue<int> DA;
	priority_queue<int, vector<int>, greater<int>> Xiao;

	for (int i = 1;i <= n;i++) {
		int x;
		cin >> x;
		// 存放: 当大顶堆为空或x小于大顶堆堆顶存入大顶堆，否则存入小顶堆
		if (DA.empty() || x <= DA.top()) {
			DA.push(x);
		}
		else {
			Xiao.push(x);
		}
		// 调度: 当大顶堆内的元素数目多于小顶堆内的元素数目+1，将大顶堆堆顶存入小顶堆
		//		 当小顶堆内的元素数目多余大顶堆内的元素数目，将小顶堆堆顶存入大顶堆
		if (DA.size() > Xiao.size() + 1) {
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