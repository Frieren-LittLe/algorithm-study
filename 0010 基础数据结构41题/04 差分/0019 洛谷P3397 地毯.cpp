#include<iostream>
#include<vector>
using namespace std;

// 洛谷-P3397 地毯
// 应用: 二维差分模板
// 特性体现: 在二维平面上铺地毯(修改矩形区域)，最后求每个点被覆盖了多少次。
//			 利用二维差分的4个角(x1,y1)+1,(x1,y2+1)-1,(x2+1,y1)-1,(x2+1,y2+)+1修改，最后二维前缀和还原

// 本题在【基础算法46题】中已有详细讲解
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	vector<vector<int>> d(n + 2, vector<int>(n + 2, 0));

	for (int i = 0;i < m;i++) {
		int x1, y1, x2 , y2;
		cin >> x1 >> y1 >> x2 >> y2;
		d[x1][y1]++;	
		d[x1][y2 + 1]--;	
		d[x2 + 1][y1]--;	
		d[x2 + 1][y2 + 1]++;
	}

	for (int i = 1;i <= n;i++) {
		for (int j = 1;j <= n;j++) {
			d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
			cout << d[i][j] << (j == n ? "" : " ");
		}
		cout << "\n";
	}
	return 0;
}