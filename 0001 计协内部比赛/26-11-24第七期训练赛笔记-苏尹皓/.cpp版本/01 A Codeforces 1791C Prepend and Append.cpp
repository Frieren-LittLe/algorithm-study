#include<iostream>
#include<vector>
#include<string>
using namespace std;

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
                // 
                cnt -= 2;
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