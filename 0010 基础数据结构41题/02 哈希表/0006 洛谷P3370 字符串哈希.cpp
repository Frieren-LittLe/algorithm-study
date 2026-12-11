// 哈希表(也叫散列表)是一种根据键值(Key)直接访问内存存储位置的数据结构
// 它通过一个哈希函数(Hash Function)，将键映射到表中的一个位置来存储和查找数据
// 核心特征:
// 1.机制的查找速度:	通过哈希函数直接计算位置，无论数据量多大，理想情况下一次寻址即可找到目标。
// 2.无序性:			元素存储不按键值顺序排列。存入1，5，3，遍历出来的顺序可能是乱的；需要有序必须额外排序
// 3.存在哈希冲突:		不同Key算出了相同索引。常用解决法:
											// - 开放寻址: 位置被占，按规则找下一个空位
											// - 拉链法: 每个位置挂一条链表(C++ unordered_map 底层常用)
// 4.空间换时间:		为了维持极速查询，通常会预分配较大内存，内存占用比数组，链表大
// 5.不适合范围查询:	只能判断"某个值在不在"，无法搞笑回答"大于50的有哪些"(区间查询应改用std::map / std::set)

// 洛谷-P3370 字符串哈希
// 应用: 把字符串当成一个大整数，通过哈希函数映射成一个整数
// 特征体现: 这是哈希最经典的入门题。利用哈希将字符串O(n)的比较将为O(1)的整数比较，常用于判断字符串是否重复出现。

// 本题在【STL混战】有详细讲解
#include<iostream>
#include<string>
#include<unordered_set>
using namespace std;

typedef unsigned long long ull;

ull Dohash(const string& s) {
	const ull base = 131;
	ull h = 0;
	for (char c : s) {
		h = h * base + (ull)c;
	}
	return h;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;
	cin.ignore();
	// 吃掉输入n后的换行符,这个很重要!

	unordered_set<ull> us;
	// set和unordered_set的区别:
	
	// set:底层实现: 通常为红黑树(一种平衡二叉搜索树)
		// 元素顺序: 有序。元素始终按照其键值升序(或自定义比较规则)排列
		// 查找/插入/删除: 对数时间复杂度,即O(log N)
		// 迭代器: 双向迭代器，可以向前和向后遍历
	
	// unordered_set:底层实现: 哈希表
				  // 元素顺序: 无序。元素的排列顺序取决于哈希函数，通常与插入顺序无关
				  // 查找/插入/删除: 平均常数时间复杂度，即O(1);但在哈希冲突严重时可能退化为O(N)
				  // 迭代器: 向前迭代器，只能向前遍历
	string s;

	for (int i = 0;i < n;i++) {
		getline(cin, s);		// 读入整行，包含空格
		us.insert(Dohash(s));	// 算哈希值并插入哈希表
	}

	cout << us.size() << '\n';
	
	return 0;
}