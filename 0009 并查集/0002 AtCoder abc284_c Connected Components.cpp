#include<iostream>
#include<vector>
#include<numeric>
#include<utility>
using namespace std;

struct DSU {
	vector<int> parent;
	// parent[i] = i 的父节点

	DSU(int n) {
		// C++ 规定构造函数必须和类型同名，创建DSU对象时自动调用
		parent.resize(n + 1);
		iota(parent.begin(), parent.end(), 0);
		// iota是<numeric>里的一个函数，作用是把一个区间依次填入连续递增的值
		// iota(起始迭代器，结束迭代器，起始值)
		// 它从"起始值"开始，每个位置加1，依次填满整个区间
		// 即parent[i] = i，每个点自成一个集合
	}

	int find(int x) {
		if (parent[x] == x)return x;
		// 自己是根，直接返回
		return parent[x] = find(parent[x]);
		// 递归找根，并把x直接挂到根上
	}

	bool unite(int a, int b) {
		int ra = find(a), rb = find(b);
		if (ra == rb)return false;
		// 如果发现a和b存在同一根，则这次无法合并
		parent[ra] = rb;
		// 否则将ra的树接在rb下，两个集合合并成同一个
		return true;
	}

	bool same(int a, int b) {
		return find(a) == find(b);
	}
};
// struct DSU 把 数据(parent数组) 和 操作(find/unite/same)打包在一起，形成一个"并查集对象"
// 这样每个并查集实例自带自己的数据和方法，调用清晰，不易出错，可复用
// DSU的全名Disjoint Set Union 直译为"不相交集合的合并"，中文名叫并查集(取"合并"和"查找"两个动作)

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N, M;
	cin >> N >> M;

	DSU dsu(N);
	// 这里的N是小括号，意思是建立一个DSU结构体，并引入N进其构造函数中

	for (int i = 0;i < M;i++) {
		int u, v;
		cin >> u >> v;
		dsu.unite(u, v);
		// 读入M条边，逐条合并两个端点
	}

	// 统计连通分量个数
	// 每个集合有且只有一个根，根满足parent[x] == x
	// 所以"根的数量"就是"连通分量的数量"
	int count = 0;
	for (int i = 1;i <= N;i++) {
		if (dsu.find(i) == i)count++;
		// i自己是根，代表一个集合
	}
	cout << count << "\n";
	return 0;
}