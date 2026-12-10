#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    map<int, unordered_map<int, int>> box;

    while (q--) {
        int op, i, j, k;
        cin >> op;

        if (op == 1) {
            cin >> i >> j >> k;
            box[i][j] = k;
        }
        else {
            cin >> i >> j;
            if (box.find(i) != box.end() && box[i].count(j)) {
                cout << box[i][j] << "\n";
            }
            else {
                cout << 0 << "\n"; 
            }
        }
    }
    return 0;
}