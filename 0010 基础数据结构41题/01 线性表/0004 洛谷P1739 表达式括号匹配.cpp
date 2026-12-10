#include <iostream>
#include <stack>
#include <string>
using namespace std;



// 洛谷-P1739 表达式括号匹配
// 对应内容: 栈的应用
// 特性体现: 利用栈的“后进先出”特性，遇到左括号入栈，遇到右括号出栈比对，是栈最经典的算法应用之一
int main() {
    string s;
    cin >> s; // 读入整个表达式字符串（题目保证没有空格）

    stack<char> st; // 定义一个字符类型的栈

    for (char c : s) {
        if (c == '(') {
            // 遇到左括号，入栈
            st.push(c);
        }
        else if (c == ')') {
            // 遇到右括号，检查栈是否为空
            if (st.empty()) {
                // 如果栈空了，说明右括号多了，直接匹配失败
                cout << "NO" << endl;
                return 0;
            }
            // 如果栈不空，说明有一个左括号跟它匹配，弹出栈顶
            st.pop();
        }
    }

    // 遍历结束后，如果栈为空，说明所有左括号都被完美匹配了
    if (st.empty()) {
        cout << "YES" << endl;
    }
    else {
        // 否则说明左括号多了（没被闭合）
        cout << "NO" << endl;
    }

    return 0;
}