#include<iostream>
#include<queue>
using namespace std;

// 洛谷- B3616 队列
// 对应内容: 队列(Queue)
// 特性体现: 队列也是一种操作受限的线性表。它只允许在表的一段(队尾)插入，另一端(队头)删除，特性是先进先出(FIFO)

// 在【STL混战】中做过本题的相关注释，详细讲解了 队列 及 运用queue容器的方式
int main() {
    int n;
    cin >> n;
    queue<int> q;
    while (n--) {
        int op, x;
        cin >> op;
        if (op == 1) {
            cin >> x;
            q.push(x);
        }
        else if (op == 2) {
            if (q.empty())cout << "ERR_CANNOT_POP" << endl;
            else q.pop();
        }
        else if (op == 3) {
            if (q.empty())cout << "ERR_CANNOT_QUERY" << endl;
            else cout << q.front() << endl;
        }
        else if (op == 4) {
            cout << q.size() << endl;
        }
    }
    return 0;
}