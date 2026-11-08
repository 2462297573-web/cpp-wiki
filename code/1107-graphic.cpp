#include<iostream>
#include<vector>
#include<queue>
using namespace std;

int main(){
    vector<vector<int>> g(7);
g[1].push_back(3); g[3].push_back(1);
g[2].push_back(3); g[3].push_back(2);
g[4].push_back(5); g[5].push_back(4);

    int n=6;
   vector<int> dist(n + 1, -1);    
   int blocks = 0;
   
for (int i = 1; i <= n; i++) {
    if (dist[i] != -1) continue;      // 已经在某个块里了
    blocks++;                          // 新的一块
    vector<int> group;
    dist[i] = 0;
    queue<int> q;
    q.push(i);
while (!q.empty()) {
    int u = q.front();                  // ① 取队头
    q.pop();                          // ② 弹出它
    group.push_back(u);                // ③ 把它放进当前连通块
    for (int v : g[u]) {             // ③ 遍历 u 的所有邻居
        if (dist[v] != -1) continue;   // ④ 发现过就跳过
        dist[v] = dist[u] + 1;            // ⑤ 新点距离 = 当前点距离 + 1
        q.push(v);                   // ⑥ 入队（这行我写好了，照着理解）
    }
}
cout<<"块"<<blocks<<"：";
for(int i=0;i<group.size();i++){
    cout<<group[i]<<" ";
}
cout<<endl;

        }
        cout<<"各点距离：";
        for(int i=1;i<=n;i++){
    cout<<dist[i]<<" ";
}

cout<<"连通块个数："<<blocks<<endl;
        return 0;}