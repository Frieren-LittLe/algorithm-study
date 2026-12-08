#include<iostream>
using namespace std;
// 一道标准的贪心题，我们用总数减去最多的强者数(即三题之中最少的做题数)即可
void solve() {
	int n;
	cin >> n;
	int a[3];
	cin >> a[0] >> a[1] >> a[2];
	int min = 15;
	for (int i = 0;i < 3;i++) {
		if (a[i] < min)min = a[i];
	}
	cout << n - min << endl;
}
int main() {
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}