#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    long long c; // c 用 long long 更保险
    cin >> n >> c;

    unordered_map<long long, int> cnt; // 键用 long long，防止溢出
    vector<long long> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
    }

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        // 避免使用 cnt[...] 自动插入新键，改用 count() 判断
        long long target = a[i] - c;
        if (cnt.count(target)) {
            ans += cnt[target];
        }
    }

    cout << ans << '\n';
    return 0;
} 