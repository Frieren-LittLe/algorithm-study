#include<iostream>
#include<map>
#include<set>
using namespace std;

void solve() {
	int n;
	cin >> n;
	set<string> a[3];
	// a[0]存A的单词集合，a[1]存B的单词集合,a[2]存c的单词集合
	map<string, int> cnt;
	// 单词s出现在几个人的集合里，(取值 1,2 或 3)

	for (int i = 0;i < 3;i++) {
		for (int j = 0;j < n;j++) {
			string x;
			cin >> x;
			if (a[i].insert(x).second) {
				// 将x插入a[i]中并检验是否插入成功
				// .second == true 表示"插入成功"(即之前x不在a[i]里)
				// .second == false 表示"插入失败"(即x已经再a[i]里了，重复单词)
				cnt[x]++;
				// 只有真正插入成功时，才给cnt[x]加1
				// 保证同一个人重复写同一个次不会让cnt多加
			}
		}
	}
	int score[3] = { 0,0,0 };
	// score[0]是A的分数，score[1]是B的分数，score[2]是C的分数

	for (auto& [s, c] : cnt) {
		// 遍历cnt中的每个单词对应的出现次数

		// 这里的auto 其实是pair<const string,int>,即map中的单元元素
		// 加& = 按引用绑定，不拷贝，零开销，还能改原值;只读时加const auto&最稳
		int pts = (c == 1 ? 3 : (c == 2 ? 1 : 0));
		// 所要添加的分数
		// 这里采用的写法叫嵌套三元运算符，普通三元运算符为"条件?值1:值2",嵌套写法为"条件?值1:(条件?值2:值3)"
		for (int i = 0;i < 3;i++) {
			if (a[i].count(s)) {
				// 检查该单词在哪个集合存在，对应的score加分
				score[i] += pts;
			}
		}
	}
	cout << score[0] << " " << score[1] << " " << score[2] << '\n';   
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}