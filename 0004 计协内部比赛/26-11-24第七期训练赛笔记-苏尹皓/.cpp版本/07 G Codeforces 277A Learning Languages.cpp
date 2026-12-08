#include<iostream>
using namespace std;

int parent[105]; // 并查集父节点数组
int rnk[105];     // 按秩合并用的秩
// 秩是并查集合并时用来比较两颗树高低的"高度上界"
// 矮树挂到高树下，防止数退化成链

void init(int n) {
    // 初始化并查集:每个人自成一个集合
    for (int i = 1;i <= n;i++) {
        parent[i] = i;
        rnk[i] = 0;
    }
}

int find(int x) {
    // 查找根节点+路径压缩
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

void unite(int a, int b) {
    // 按秩合并两个集合
    int ra = find(a), rb = find(b);
    if (ra == rb)return;
    // 两根相同不用合并
    if (rnk[ra] < rnk[rb]) {
        int tmp = ra;ra = rb;rb = tmp;
        // 让ra和rb的值互换，保证 ra 秩不小于 rb
    }
    parent[rb] = ra;
    // 把较矮的树挂到较高的树下
    if (rnk[ra] == rnk[rb]) rnk[ra]++;
    // 高度相同时合并后高度+1
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    init(n);

    int fP[105] = { 0 };
    // fP[x] 表示第一个会语言x的人的编号(0 表示还没有人)

    bool anyL = false;
    // 是否至少有一个人会至少一种语言
    // 有可能三个员工会的语言种数都是"0",此时所有员工需要学同一种语言

    for (int i = 1;i <= n;i++) {
        int k;
        cin >> k;
        if (k > 0)anyL = true;

        for (int j = 0;j < k;j++) {
            int x;
            cin >> x;
            if (fP[x] == 0) {
                // 该语言还没有被代表，登记当前人为第一个会它的人
                fP[x] = i;
            }
            else {
                // 之前已经有人会这门语言，把i与那个代表合并
                unite(i, fP[x]);
            }
        }
    }

    if (!anyL) {
        // 特判:所有人都不会任何语言，让每个人都学同一门语言
        cout << n << "\n";
        return 0;
    }

    int com = 0;
    // 统计连通块数量:根节点是自己的节点数就是集合数
    for (int i = 1;i <= n;i++) {
        if (find(i) == i)com++;
    }
    cout << com - 1 << '\n';
    // k个连通块最少需要k - 1次操作来串连(让k-1个人学1个人会的语言)
    return 0;
}