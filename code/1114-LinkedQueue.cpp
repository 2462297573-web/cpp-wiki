#include<iostream>
#include<cassert>
#include<vector>
using namespace std;
struct Node{
    int val;
    Node* next;
    Node(int v,Node* n=nullptr):val(v),next(n){}

};

class LinkedQueue{
    Node* head;
    Node* tail;
    public:
    LinkedQueue():head(nullptr),tail(nullptr){}
    void push(int v){
        Node* p=new Node(v);
        if(head==nullptr){
            head=tail=p;
        }
        else{
        tail->next= p;
        tail=tail->next;
        }
    }
    void pop(){
         assert(head != nullptr);
    Node* old = head;          // ① 先存要删的
    head = head->next;         // ② 头后移
    if (head == nullptr) tail = nullptr;   // ③ 变空了，尾巴也要清（赋值！）
    delete old;                // ④ 还内存
    }
    int getFront() const{
        return head->val;
    }
    bool empty() const{
        return (head==nullptr);
    }
};

int main(){
    LinkedQueue lq;
lq.push(1); lq.push(2); lq.push(3);
cout << lq.getFront() << endl;   // 1
lq.pop(); lq.pop();
cout << lq.getFront() << endl;   // 3
lq.pop();
cout << lq.empty() << endl;      // 1
lq.push(9);                      // ← 空队列再入队（测 tail 有没有被正确重置）
cout << lq.getFront() << endl;   // 9
int n=5;
vector<int> dist(n + 1, -1);
vector<vector<int>> g(n+1);
g[1].push_back(2); g[2].push_back(1);
g[1].push_back(3); g[3].push_back(1);
g[2].push_back(4); g[4].push_back(2);
g[3].push_back(4); g[4].push_back(3);
g[4].push_back(5); g[5].push_back(4);

LinkedQueue q;
q.push(1);
dist[1] = 0;
while (!q.empty()) {
    int u = q.getFront();
    q.pop();
    for (int v : g[u]) {
        if (dist[v] != -1) continue;
        dist[v] = dist[u] + 1;
        q.push(v);
    }
}

for (int i = 1; i <= n; i++) cout << dist[i] << " ";
cout << endl;

return 0;
}