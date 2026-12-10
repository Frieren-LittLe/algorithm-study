#include<iostream>
#include<queue>
using namespace std;


// 洛谷-P1996 约瑟夫问题
// 对应内容: 循环列表/队列
// 特性体现: 通过通过模拟环形结构来不断删除和重排元素，利用线性表的链式结构可以高效解决
//			 或者用队列（每次把前面的人移到队尾）来模拟
// 以下是队列模拟版本的代码(在【STL混战】中也有详细讲解)
int main() {
	int n, m;
	cin >> n >> m;
	queue<int> q;

	for (int i = 1;i <= n;i++) {
		q.push(i);
	}
	while (!q.empty()) {
		for (int i = 1;i < m;i++) {
			q.push(q.front());
			q.pop();
		}
		cout << q.front() << " ";
		q.pop();
	}
	return 0;
}