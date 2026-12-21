#include <iostream>
#include <algorithm>
using namespace std;

const int MAXN = 1000000;
int cacheLen[MAXN + 5]; // 记忆化数组：记录已算过的数的周期长度

// 计算 n 按 3n+1 规则变换到 1 的序列长度（包含起点 n 和终点 1）
int getLen(long long n) {
    if (n == 1) return 1;
    // 只缓存 <= MAXN 的结果，中间值可能很大，所以参数用 long long 防溢出
    if (n <= MAXN && cacheLen[n] != 0) return cacheLen[n];

    int res = (n % 2 == 1) ? (1 + getLen(3 * n + 1)) : (1 + getLen(n / 2));
    if (n <= MAXN) cacheLen[n] = res;
    return res;
}

int main() {
    int a, b;
    while (cin >> a >> b) {
        // 注意：输入的 a 可能大于 b，遍历时要取 [lo, hi]，
        // 但输出时必须保持原输入顺序 a b
        int lo = min(a, b);
        int hi = max(a, b);
        int best = 0;

        for (int x = lo; x <= hi; x++) {
            best = max(best, getLen(x));
        }

        cout << a << " " << b << " " << best << "\n";
    }
    return 0;
}
