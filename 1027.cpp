#include <iostream>
#include <algorithm> // next_permutation 在这个头文件里
using namespace std;

int a[1005]; // 用来存 1 到 N 的排列（N 最大 1000，稍微开大一点防越界）

int main() {
    int N, M;
    // 多组数据读到文件结束（EOF）
    while (cin >> N >> M) {
        // 1. 先构造第 1 小的排列：1, 2, 3, ..., N
        for (int i = 0; i < N; i++) {
            a[i] = i + 1;
        }

        // 2. 现在已经是第 1 小了，再往后翻 M - 1 次就是第 M 小
        // next_permutation(起始位置, 结束位置的下一位)
        for (int i = 1; i < M; i++) {
            next_permutation(a, a + N);
        }

        // 3. 输出结果（注意：最后一个数后面不能有空格！）
        for (int i = 0; i < N; i++) {
            if (i > 0) cout << " "; // 除了第 1 个数，每个数前面先打一个空格
            cout << a[i];
        }
        cout << "\n";
    }
    return 0;
}