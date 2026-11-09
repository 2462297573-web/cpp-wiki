#include<iostream>
#include<vector>
#include<queue>
using namespace std;
int n=6; 
vector<bool> visited(n+1, false);
void dfs(int u,vector<vector<int>>& g){
    if(visited[u])return;
    visited[u]=true;
    cout<<u<<" ";
    for(int v:g[u]){
        dfs(v,g);
    }
}

int main(){
    vector<vector<int>> g(7);
g[1].push_back(3); g[3].push_back(1);
g[2].push_back(3); g[3].push_back(2);
g[4].push_back(5); g[5].push_back(4);

    int n=6;
   vector<int> dist(n + 1, -1);    
   int blocks = 0;
   
for (int i = 1; i <= n; i++) {
    if (visited[i]) continue;      // 已经在某个块里了
    blocks++;                          // 新的一块
    
    dist[i] = 0;
    cout<<"块"<<blocks<<"：";
   dfs(i,g);
cout<<endl;

        }

cout<<"连通块个数："<<blocks<<endl;
        return 0;}