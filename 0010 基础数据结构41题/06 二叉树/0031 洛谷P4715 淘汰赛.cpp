#include<iostream>
using namespace std;

// 本题的巧妙之处在于: 只需要知道根节点的两个孩子的能力值，就能确定亚军。
// 而这两个孩子恰好就是 左半区的最大值 和 右半区的最大值
// 因此可以用线性扫描直接求出，不需要真正建树或递归模拟。时间复杂度O（2^n）,空间O（1）

int main() {
	int n;
	cin >> n;
	int toltal = 1 << n;
	// 1 << n 是 位运算求2^n，等价于int total = pow(2,n);，但更快更精确
	// 1 是整数1，二进制为000...0001
	// << 是左移运算符: 把二进制整体向左移动 n 位，右边补0
	// 左移 n 位相当于乘以2^n

	int half = toltal / 2;
	int maxL = -1, idL = 0;// 前半区最大值及编号
	int maxR = -1, idR = 0;// 后半区最大值及编号

	for (int i = 1;i <= total;i++) {
		int x;
		cin >> x;
		if (i <= half) {
			if (x > maxL) { 
				maxL = x;idL = i;
			}
			else {
				if (x > maxR) {
					maxR = x;
					idR = i;
				}
			}
		}
	}
	if (maxL > maxR)cout << idR;
	else cout << idL;
	return 0;
}