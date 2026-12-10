#include<iostream>
#include<stack>
#include<string>
using namespace std;

// 洛谷-B3614 栈
// 对应内容: 栈(Stack)
// 特性体现: 栈是一种操作受限的线性表。它只允许在表的一端(栈顶)进行插入和删除。特性是后进先出(LIFO)

// 在【STL混战】中做过本题的相关注释，详细讲解了 栈 及 运用stack容器的方式
int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int T;
	cin >> T;
	while (T--) {
		stack<unsigned long long > st;
		int n;
		cin >> n;
		while (n--) {
			string op;
			cin >> op;
			if (op == "push") {
				unsigned long long x;
				cin >> x;
				st.push(x);
			}
			else if (op == "pop") {
				if (st.empty())cout << "Empty" << endl;
				else st.pop();
			}
			else if (op == "query") {
				if (st.empty())cout << "Anguei!" << endl;
				else cout << st.top() << endl;
			}
			else if (op == "size") {
				cout << st.size() << endl;
			}
		}
	}
	return 0;
}