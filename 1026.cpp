 #include <iostream>
#include <queue>
#include <vector>
using namespace std;

const int INF = 1000000000; // 用一个很大的数表示“无穷大”（目前到不了）

int N, M;
char maze[105][105];     // 存迷宫地图
int minTime[105][105];   // minTime[x][y]：到 (x, y) 目前已知的最少秒数
int preX[105][105];      // 纸条：到 (x, y) 的上一个格子的行号
int preY[105][105];      // 纸条：到 (x, y) 的上一个格子的列号

// 上、下、左、右 四个方向
int dx[4] = {-1, 1, 0, 0};
int dy[4] = { 0, 0,-1, 1};

// 打包一个状态：位置 (x, y) 以及走到这里总共花了 t 秒
struct Node {
    int x, y, t;

    // 【升级点1】告诉优先队列怎么排队：
    // C++ 的 priority_queue 默认把“大的”放最前面，
    // 这里反着写 > ，就能让“时间 t 最小的”排在最前面！
    bool operator<(const Node& other) const {
        return t > other.t;
    }
};

int main() {
    // 题目说有多组数据，直到文件结束(EOF)，C++ 就这么写
    while (cin >> N >> M) {
        // 1. 读入迷宫（每次读一行字符串）
        for (int i = 0; i < N; i++) {
            cin >> maze[i];
        }

        // 2. 每组数据开始前，先初始化数组
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                minTime[i][j] = INF; // 一开始默认所有格子都到不了
                preX[i][j] = -1;     // -1 表示没有上一个格子
                preY[i][j] = -1;
            }
        }

        // 3. 开始优先队列 BFS（也就是 Dijkstra）
        priority_queue<Node> pq;
        minTime[0][0] = 0;
        Node start = {0, 0, 0};
        pq.push(start);

        while (!pq.empty()) {
            Node cur = pq.top(); // 注意：优先队列看队头是 .top()，不是 .front()
            pq.pop();

            // 如果之前已经有更快的走法到过这里，当前这条慢路线直接扔掉
            if (cur.t > minTime[cur.x][cur.y]) continue;

            // 如果已经到达终点，就可以停下来了！
            if (cur.x == N - 1 && cur.y == M - 1) break;

            // 尝试往四个方向走
            for (int d = 0; d < 4; d++) {
                int nx = cur.x + dx[d];
                int ny = cur.y + dy[d];

                // 不能越界，也不能踩陷阱 'X'
                if (nx < 0 || nx >= N || ny < 0 || ny >= M) continue;
                if (maze[nx][ny] == 'X') continue;

                // 【升级点2】计算走到 (nx, ny) 这一步要花几秒
                int cost = 1; // 走路本身花 1 秒
                if (maze[nx][ny] >= '1' && maze[nx][ny] <= '9') {
                    // 字符 '2' 减去字符 '0'，就会变成整数 2
                    cost += (maze[nx][ny] - '0');
                }

                int nextTime = cur.t + cost;

                // 如果这条路比之前记录的更快，就更新！
                if (nextTime < minTime[nx][ny]) {
                    minTime[nx][ny] = nextTime;
                    // 【升级点3】留纸条：记录 (nx, ny) 是从 (cur.x, cur.y) 走过来的
                    preX[nx][ny] = cur.x;
                    preY[nx][ny] = cur.y;

                    Node nxt = {nx, ny, nextTime};
                    pq.push(nxt);
                }
            }
        }

        // 4. 输出结果
        if (minTime[N - 1][M - 1] == INF) {
            cout << "God please help our poor hero.\n";
        } else {
            cout << "It takes " << minTime[N - 1][M - 1]
                 << " seconds to reach the target position, let me show you the way.\n";

            // 用两个动态数组 vector 顺着纸条从终点倒推回起点
            vector<int> pathX, pathY;
            int x = N - 1, y = M - 1;
            while (x != -1 && y != -1) {
                pathX.push_back(x);
                pathY.push_back(y);
                int px = preX[x][y];
                int py = preY[x][y];
                x = px;
                y = py;
            }

            // 刚才存的顺序是：终点 -> ... -> 起点
            // 所以倒着遍历（从末尾走到下标 1），就是：起点 -> ... -> 终点
            int sec = 0; // 秒表，从 0 开始数
            for (int i = (int)pathX.size() - 1; i > 0; i--) {
                int x1 = pathX[i],     y1 = pathY[i];     // 当前格子
                int x2 = pathX[i - 1], y2 = pathY[i - 1]; // 要走去的下一个格子

                // 打印走路的 1 秒
                sec++;
                cout << sec << "s:(" << x1 << "," << y1 << ")->(" << x2 << "," << y2 << ")\n";

                // 如果走进去的这个格子有怪物，再打印打怪的几秒
                if (maze[x2][y2] >= '1' && maze[x2][y2] <= '9') {
                    int hp = maze[x2][y2] - '0';
                    for (int k = 0; k < hp; k++) {
                        sec++;
                        cout << sec << "s:FIGHT AT (" << x2 << "," << y2 << ")\n";
                    }
                }
            }
        }
        cout << "FINISH\n";
    }
    return 0;
}