#include <iostream>
using namespace std;

const int MAXN = 120;
long long dp[MAXN + 5]; // dp[j] 表示整数 j 的无序拆分数（正整数相加）

int main() {
    // 预处理：完全背包求整数拆分
    // dp[0] = 1 表示“凑出 0”只有 1 种方式（什么都不选）
    dp[0] = 1;
    // 外层枚举允许使用的正整数 i（从小到大枚举，保证 3+1 和 1+3 只算一种）
    for (int i = 1; i <= MAXN; i++) {
        // 内层正序更新，表示每个正整数 i 可以重复使用多次
        for (int j = i; j <= MAXN; j++) {
            dp[j] += dp[j - i];
        }
    }

    int N;
    while (cin >> N) {
        cout << dp[N] << "\n";
    }
    return 0;
}
