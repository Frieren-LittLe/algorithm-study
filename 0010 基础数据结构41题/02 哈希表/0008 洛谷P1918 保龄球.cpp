#include<iostream>
#include<unordered_map>
using namespace std;

// 洛谷-P1918 保龄球
// 应用: 通常涉及统计某种状态或组合出现的次数
// 特征体现: 利用哈希表(如std::unordered_map)记录某个状态出现了多少次，避免暴力枚举
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	unordered_map<int, int> mp;
	// map和unordered_map的区别:

	// set:底层实现: 通常为红黑树(平衡二叉搜索树)
		// 元素顺序: 有序。按照其键值升序(或自定义比较规则)排列
		// 查找/插入/删除: 对数时间复杂度,即O(log N)
		// 迭代器: 双向迭代器，可以向前和向后遍历
		// 键的要求: 键类型必须能比较大小(有opreator< 或自定义比较器)
		
	// unordered_set:底层实现: 哈希表
				  // 元素顺序: 无序。元素的排列顺序取决于哈希函数，通常与插入顺序无关
				  // 查找/插入/删除: 平均常数时间复杂度，即O(1);但在哈希冲突严重时可能退化为O(N)
				  // 迭代器: 向前迭代器，只能向前遍历
				  // 键的类型必须能哈希 (有std::hash特化或自定义哈希函数)
	
	for (int i = 1;i <= n;i++) {
		int bottles;
		// 本题需结合键值反转思想，用value存发射点，用key存发射位置的球的数量
		mp[bottles] = i;
	}

	int Q;
	cin >> Q;
	while (Q--) {
		int m;
		cin >> m;
		cout << mp[m] << '\n';
		// 当查询的key不存在时，operator[]会自动插入一个默认值并返回。
		// 对于int来说，默认值就是0，所以mp[m]在不存在的查询下正好输出0,完美符合题目要求
	}
	return 0;
}