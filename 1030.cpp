#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

// 计算编号 x 在三角网格中的三个方向坐标：
// r: 所在行号（从上往下，第 r 行包含 (r-1)^2 + 1 ~ r^2）
// L: 左斜线编号（从左往右，同方向的斜带编号相同）
// R: 右斜线编号（从右往左，同方向的斜带编号相同）
void getCoord(long long x, long long &r, long long &L, long long &R) {
    r = (long long)sqrt((double)(x - 1)) + 1;
    // 用整数平方修正，避免浮点开方误差
    while ((r - 1) * (r - 1) >= x) r--;
    while (r * r < x) r++;

    L = (x - (r - 1) * (r - 1) + 1) / 2;
    R = (r * r - x) / 2 + 1;
}

int main() {
    long long m, n;
    while (cin >> m >> n) {
        long long r1, L1, R1;
        long long r2, L2, R2;
        getCoord(m, r1, L1, R1);
        getCoord(n, r2, L2, R2);

        // 最短跨边步数等于三个方向坐标差的绝对值之和
        long long ans = llabs(r1 - r2) + llabs(L1 - L2) + llabs(R1 - R2);
        cout << ans << "\n";
    }
    return 0;
}
