#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

struct Element {
    double sum; // 所有人对这个元素的总满意度
    int id;     // 元素编号（从 1 开始）
};

// 第一次排序：挑选前 K 个元素
// 按总满意度降序；总分相同时（考虑浮点误差），编号小的优先
bool cmpScore(const Element &a, const Element &b) {
    if (fabs(a.sum - b.sum) > 1e-9) {
        return a.sum > b.sum;
    }
    return a.id < b.id;
}

// 第二次排序：题目要求输出时按编号从大到小排列
bool cmpIdDesc(const Element &a, const Element &b) {
    return a.id > b.id;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    while (cin >> N >> M >> K) {
        vector<Element> elems(M);
        for (int j = 0; j < M; j++) {
            elems[j].sum = 0.0;
            elems[j].id = j + 1;
        }

        // 读入 N 个人对 M 个元素的评分并累加
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                double score;
                cin >> score;
                elems[j].sum += score;
            }
        }

        // 1. 选出总分最高的 K 个元素（同分优先选编号小的）
        sort(elems.begin(), elems.end(), cmpScore);
        // 2. 将选出的前 K 个元素按编号降序排列，用于输出
        sort(elems.begin(), elems.begin() + K, cmpIdDesc);

        for (int i = 0; i < K; i++) {
            if (i > 0) cout << " "; // 行末不留多余空格
            cout << elems[i].id;
        }
        cout << "\n";
    }
    return 0;
}
