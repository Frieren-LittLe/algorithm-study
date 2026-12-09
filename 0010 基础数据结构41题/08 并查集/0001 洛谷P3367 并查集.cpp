#include<iostream>
#include<vector>
using namespace std;

int parent[200005];

void init(int n) {
	for (int i = 1;i <= n;i++) {
		parent[i] = i;
	}
}

int find(int x) {
	if (parent[x] == x) {
		return x;
	}
	return parent[x] = find(parent[x]);
}

void unite(int x, int y) {
	int fx = find(x);
	int fy = find(y);

	if (fx != fy) {
		parent[fx] = fy;
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	int op;

	init(n);

	for (int i = 0;i < m;i++) {
		cin >> op;
		if (op == 1) {
			int x, y;
			cin >> x >> y;
			unite(x, y);
		}

		else {
			int x, y;
			cin >> x >> y;
			if (find(x) != find(y)) {
				cout << "N" << '\n';
			}
			else {
				cout << "Y" << '\n';
			}
		}
	}
	return 0;
}