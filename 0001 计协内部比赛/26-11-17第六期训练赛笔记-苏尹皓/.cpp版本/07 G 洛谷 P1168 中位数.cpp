#include<iostream>
#include<queue>
using namespace std;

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
		if (DA.empty() || x <= DA.top()) {
			DA.push(x);
		}
		else {
			Xiao.push(x);
		}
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