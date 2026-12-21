#include <iostream>
using namespace std;

int main() {
    // N 最大可达 999999，关闭同步加速输入输出
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    while (cin >> N) {
        // Boyer-Moore 摩尔投票法：时间 O(N)，额外空间 O(1)
        // 因为题目保证有一个数出现次数 >= (N + 1) / 2，
        // 每次把两个不同的数两两抵消，最后留下的一定是它
        long long ans = 0, x;
        int cnt = 0;

        for (int i = 0; i < N; i++) {
            cin >> x;
            if (cnt == 0) {
                ans = x;
                cnt = 1;
            } else if (x == ans) {
                cnt++;
            } else {
                cnt--;
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
