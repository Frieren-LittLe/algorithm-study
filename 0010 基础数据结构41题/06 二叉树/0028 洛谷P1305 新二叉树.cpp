#include<iostream>
using namespace std;

// 洛谷-P1305 新二叉树
// 特性体现: 给出节点父子关系，要求输出前序遍历。考察如何用数组/结构体存储左右孩子，再递归输出
struct node {
	char l, r;
};

node tree[130];
// 专门一个数组用来存节点，容量为130是因为ASCII码的总数小于130，任何符号都能存，包括26个小写字母

void pre(char u) {
	if (u == '*')return;
	cout << u;
	pre(tree[u].l);
	pre(tree[u].r);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n;
	cin >> n;
	char u;
	for (int i = 0;i < n;i++) {
		char d, l, r;
		cin >> d >> l >> r;
		if (i == 0) u = d;
		tree[d].l = l;
		tree[d].r = r;
	}
	pre(u);
	cout << '\n';
	return 0;
}