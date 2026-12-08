#include<iostream>
using namespace std;
// 本题是一道并查集的经典入门题
// 并查集是一种管理元素分组的数据结构
// 核心操作为 find找根 union合并
// 每个元素用"根元素"作代表，find(a) == find(b)即同组(亲戚)
// 关键优化:路径压缩fa[x] = find(fa[x])，把查找的时间复杂度降到近乎O(1);
const int N = 5005;
int fa[N];
// fa用键表示某个数，用值表示这个数的直接上级
void init(int n) {
	// init是initialize的缩写，意思是初始化,注意初始化时要填入n
	// 这个函数的作用是初始化并查集:让每个人一开始各自成为一格独立的集合，即每个节点的父节点指向自己
	for (int i = 1;i <= n;i++)fa[i] = i;
}




int find(int x) {
	// find(x)顺着fa[x]的上级一路往上找，最终找到根节点
	if (fa[x] == x)return x;
	// 如果x == fa[x]代表此时x已经没有更上一层了，返回x
	return fa[x] = find(fa[x]);
	// 如果 x != fa[x]代表此时fx[x]存在上一层，再去找fx[fx[x]]
	// 这段不断的用内层的fa[x]直接把外层的fa[x]给覆盖了，覆盖恰恰是新手难以理解的部分,多去感受即可
}

void unite(int x, int y) {
	// unite的意思为联合，合并
	int fx = find(x), fy = find(y);
	// 寻找两个数的根节点
	if (fx != fy)fa[fx] = fy;
	// 如果两个根节点不同，就让一个节点及其下方的树接在另一个节点的下面
	// 拼在一起形成树状
}




int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m, q;
	cin >> n >> m >> q;
	init(n);
	// 先初始化

	for (int i = 0;i < m;i++) {
		int a, b;
		cin >> a >> b;
		unite(a, b);
	}
	// 将这些独立的数联系起来

	for (int i = 0;i < q;i++) {
		int a, b;
		cin >> a >> b;
		if (find(a) == find(b))cout << "Yes\n";
		else cout << "No\n";
	}
	// 如果两个数存在同一根节点，则证明其具有亲戚关系，输出Yes,否则输出No
	return 0;
}