#include<iostream>
#include<string>
using namespace std;

// 洛谷-P1030 求先序排列
// 特性体现: 已知中序和后序，求前序。 
//			 核心是: 后序的最后一个节点是根，在中序中找到根的为止，将序列分成左右子树，递归重建
// (本题保证二叉树中的每个元素都不同)

// 前序: 根 -> 左 -> 右
// 中序: 左 -> 根 -> 右
// 后续: 左 -> 右 -> 根
void solve(string mid, string post){
	if (mid.empty()) return;
	char root = post.back();	// 后序最后一个节点是根
	cout << root;				
	int k = mid.find(root);		// 中序特性: 根之前的都是左子树，根之后的都是右子树，定位出中序的位置
	solve(mid.substr(0, k), post.substr(0, k));
	solve(mid.substr(k + 1), post.substr(k, post.size() - k - 1));
	
	// substr定义在<string>中，用来截取子串.它不会修改原字符串，而是返回一个新的字符串。
	// 字符串名.substr(起始位置, 截取长度),不加截取长度默认截到底

	// 先切出左右最长的子树，再在子树中继续切分(顺序为先左后右)，不断输出节点，就可以将前序完完整整得输出来了
}

int main() {
	string mid, post;
	cin >> mid >> post;
	solve(mid, post);
	return 0;
}