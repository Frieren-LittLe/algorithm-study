#include<iostream>
#include<vector>
#include<string>
using namespace std;
// 本题是一道我们可以自然体会到的利用"逆向还原"思想的题

// 既然每次操作都会在最外层成对增加-'0'-'1'，那么只要当前字符串的首尾字符不同，
// 它们就一定可以被当作最后一次操作还原掉，字符串长度减2

// 一旦遇到首位字符相同，就说明这一层不可能有题目规定的操作生成，剥离必须立刻停止
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        string s;
        cin >> s;

        int cnt = n;
        int l = 0;
        int r = n - 1;
        while (l < r) {
            if (s[l] - '0' + s[r] - '0' == 1) {
                // 由于原串是01串，s[l] - '0' + s[r] - '0' == 1等价于直接写s[l] != s[r]
                cnt -= 2;
                // 也可以优化掉cnt,直接写R - L + 1
                l++;
                r--;
            }
            else {
                break;
            }
        }
        cout << cnt << '\n';
    }
    return 0;
}