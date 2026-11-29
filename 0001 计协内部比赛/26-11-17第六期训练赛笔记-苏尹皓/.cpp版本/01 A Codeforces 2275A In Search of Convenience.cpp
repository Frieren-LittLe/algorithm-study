#include<iostream>
#include<cmath>
using namespace std;

void solve() {
    int x0, y0, R;
    cin >> x0 >> y0 >> R;
    for (int x = x0 - 25;x <= x0 + 25;x++) {
        for (int y = y0 - 25;y <= y0 + 25;y++) {
            if (pow(x0 - x, 2) + pow(y0 - y, 2) == pow(R, 2)) {
                cout << x << " " << y << endl;
                return;
            }
        }
    }

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}