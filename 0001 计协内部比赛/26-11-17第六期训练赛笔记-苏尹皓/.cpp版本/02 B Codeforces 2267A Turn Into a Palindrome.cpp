// 一道很标准的"对向双指针题":
// 从字符串两端一个一个扫描检查是否匹对
// 如果不匹对，检查这两个指针有，若其中一个为c，则只需修改另一个指针，消耗一次代价
// 若两个都不为c，则需要消耗两次代价使得两个指针均为c
#include<iostream>
#include<string>
using namespace std;

void solve() {
    int n;
    cin >> n;

    char c;
    cin >> c;
    string s;
    cin >> s;
    int l = 0;
    int r = n - 1;
    int cnt = 0;
    while (l < r) {
        if (s[l] != s[r]) {
            if (s[l] == c || s[r] == c) {
                cnt++;
            }
            else {
                cnt += 2;
            }
        }
        l++;
        r--;
    }
    cout << cnt << endl;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}