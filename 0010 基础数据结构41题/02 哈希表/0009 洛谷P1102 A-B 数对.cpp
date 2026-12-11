#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// 洛谷-P1102 A-B数对
// 应用: 寻找数组中满足A-B=C的数对
// 特征体现: 典型的"空间换时间"。把数组所有元素存入哈希表并记录出现次数，然后遍历数组，
//           对于每个A，去哈希表里查A-C是否存在。将原本O(n^2)的暴力枚举降到了O(n)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    long long c; // c的最大数据为2^30, 用 long long
    cin >> n >> c;

    unordered_map<long long, int> cnt;
    vector<long long> a(n);
    // 用vector数组方便我们枚举所有的a值，省去写复杂的map迭代器的写法来枚举

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
        // 用cnt记录所有数字出现的次数
    }

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        // 避免使用 cnt[...] 自动插入新键，改用 count() 判断
        long long target = a[i] - c;
        // 枚举vector中的所有a值，对可能的 b 值计数，若b值在cnt中出现k次，则当前A能和B组成k对
        if (cnt.count(target)) {
            ans += cnt[target];
        }
    }

    cout << ans << '\n';
    return 0;
} 