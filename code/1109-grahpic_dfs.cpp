#include<iostream>
#include<vector>
#include<map>
using namespace std;

int n=4; 
vector<bool> visited(n+1, false);

void dfs(int u,vector<vector<int>>& g){
    if(visited[u])return;
    visited[u]=true;
    cout<<u<<" ";
    for(int v:g[u]){
        dfs(v,g);
    }
}

int main()
{
     
    vector<vector<int>> g(n+1);
    g[1].push_back(2);g[2].push_back(1);
    g[1].push_back(3);g[3].push_back(1);
    g[2].push_back(4);g[4].push_back(2);
    g[3].push_back(4);g[4].push_back(3);
    
    dfs(1,g);
    return 0;
}
  
