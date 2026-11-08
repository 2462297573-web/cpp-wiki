#include<iostream>
#include<vector>
#include<queue>
using namespace std;

int main(){
    vector<vector<int>> g(6);
g[1].push_back(2); g[2].push_back(4);g[2].push_back(1);
g[1].push_back(3); g[3].push_back(1);
g[4].push_back(2); g[4].push_back(5);g[5].push_back(4);

    int n=5;
   vector<int> dist(n + 1, -1);     // 全部 -1：没发现过
   queue<int> q;
   q.push(1);
   dist[1] = 0;                     // 起点到自己是 0 步

while (!q.empty()) {
    int u = q.front();                  // ① 取队头
    q.pop();                          // ② 弹出它
    for (int v : g[u]) {             // ③ 遍历 u 的所有邻居
        if (dist[v] != -1) continue;   // ④ 发现过就跳过
        dist[v] = dist[u] + 1;            // ⑤ 新点距离 = 当前点距离 + 1
        q.push(v);                   // ⑥ 入队（这行我写好了，照着理解）
    }
}
for(int i=1;i<=n;i++){
    cout<<dist[i]<<" ";
}

return 0;
}