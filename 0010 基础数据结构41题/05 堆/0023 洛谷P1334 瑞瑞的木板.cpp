#include<iostream>
#include<queue>
using namespace std;

// 洛谷-P1334 瑞瑞的木棍
// 对应内容: 堆在贪心中的应用
// 特性体现: 把木棍砍成更短，最小化总代价。同样是不断找最小的两段合并(与合并果子同源的贪心)，用小根堆高效维护最小值

// n 段小木棍总能拼回原来那根大木棍,因为总长就是所有目标长度之和，拼合只是逆过程
// 切一刀的代价 = 反过来合并时新木棍的长度
// 每次挑两根最短的合并，直到合成一根，总代价最小
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n;
	cin >> n;

	priority_queue<int, vector<int>, greater<int>> pq;

	for (int i = 0;i < n;i++) {
		int x;
		cin >> x;
		pq.push(x);
	}
	int ans = 0;

	while (n > 1) {
		int a = pq.top();
		pq.pop();
		int b = pq.top();
		pq.pop();
		int c = a + b;
		pq.push(c);
		ans += c;
	}

	cout << ans << '\n';
	return 0;
}