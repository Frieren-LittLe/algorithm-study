#include<iostream>
using namespace std;

// 洛谷-P4913 二叉树深度
// 特性体现: 利用递归(dfs)求最大深度
const int MAXN = 1e6 + 10;

struct node {
	int l, r;
};

node tree[MAXN];
int n, ans;

void dfs(int id, int cnt) {
	if (id == 0)return;
	ans = max(ans, cnt);
	dfs(tree[id].l, cnt + 1);
	dfs(tree[id].r, cnt + 1);
}

int main() {
	ios::sync_with_stdio(false);
	cin >> n;
	for (int i = 1;i <= n;i++) cin >> tree[i].l >> tree[i].r;
	dfs(1, 1);
	cout << ans << '\n';
	return 0;
}