#include <iostream>
#include <queue>
#include <string>
#include <cmath>
#include <vector>
using namespace std;

// 洛谷-P1878 舞蹈课
// 对应内容: 使用堆维护最小值，手写堆
// 特征体现: 把若干组相邻异性的差值放入堆中，每次弹出最小的差值进行配对/删除。
//           然后更新新产生的相邻查值。堆在这里作为动态维护最小值的容器
const int N = 200005;

int n, a[N], pre[N], nxt[N];
bool dead[N];   // 表示已经出列的人
string s;

struct P {
    int l, r;
    bool operator<(const P& o) const {
        // oprerator是C++的一个关键字，用来做"运算符重载": 
        //          给已有运算符( + , - , * , / , < , > , == , [] , () 等)追加一种针对自定义类型的用法
        // (const P& o)表示再额外引入一个P类型的变量(暂且称其为o，则该变量的 l , r 为 o.l 和 o.r)
        // 注意原来开P时就开好的 l 和 r 还是存在的，也就是说有一个外层的P(this)和一个引入的P(o)
        // 末尾的cost表示:this(当前对象)不能被修改
        int d1 = abs(a[l] - a[r]), d2 = abs(a[o.l] - a[o.r]);
        // d1是this对的舞蹈技术相差值，d2是o对的舞蹈计算相差值
        if (d1 != d2) return d1 > d2;
        return l > o.l;
        // 为什么要修改 "<" 号呢，因为priority_queue默认大根堆，内部就是靠 < 比较的
        // 原版大根堆的规则为: a的值小于b的值，a < b 为真
        // 新堆的规则为:       b 的差值更小且更靠左，a < b 为真
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> s;
    s = " " + s;
    // s = " " + s; 这一步操作可以使s由0_indexed改为1 _indexed
    for (int i = 1; i <= n; i++) cin >> a[i];

    priority_queue<P> pq;   // 用来存待定答案的堆(即相邻异性对)
    vector<P> ans;          // 用来存输出的答案
    // 开一个数组专门用来存入和输出答案
    for (int i = 1; i <= n; i++) {
        pre[i] = i - 1;
        nxt[i] = i + 1;
        if (i < n && s[i] != s[i + 1]) pq.push({ i, i + 1 });
        // pre[i]要一直赋值到n，因为假使最右端那对删掉后，不用 pre[l] 更新 nxt[L] 的话，a[n - 2] 的右指针还会指着已删的 a[n - 1]
        // 同理，nxt[i]要从1就开始赋值
        // 发现异性对就存入堆中
    }

    while (!pq.empty()) {
        auto [l, r] = pq.top();
        pq.pop();

        if (dead[l] || dead[r] || nxt[l] != r) continue;
        // 如果这对有人出列了就直接看下一对
        dead[l] = dead[r] = true;
        ans.push_back({ l, r });
        // 没出列就存入答案数组中，并标记为出列
        int L = pre[l], R = nxt[r];
        nxt[L] = R;
        pre[R] = L;
        // 原本连接关系为: L - l - r - R
        // 新连接关系为  : L - R (l和r被移除)
        if (L >= 1 && R <= n && s[L] != s[R])
        // 因为&& 是短路求值，所以提前判断L >= 1和R <= n，防止L, R越界导致s[L], s[R]报错
            pq.push({ L, R });
        // 当 L和R都不越界且不相等事，存入待定判定的堆中
    }

    cout << ans.size() << '\n';
    for (auto& p : ans) cout << p.l << ' ' << p.r << '\n';

    return 0;
}