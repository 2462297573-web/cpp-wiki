#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct Node {
    string key;
    int value;
    Node* next;
    Node(string k, int v, Node* n = nullptr) : key(k), value(v), next(n) {}
};

class HashMap {
    vector<Node*> buckets;
    int count;
public:
    HashMap():buckets(10,nullptr),count(0){}

    int bucketCount(){
        return buckets.size();
    }

    int hashIndex(string k,int N){
        int sum = 0;
    for (int i = 0; i < (int)k.size(); i++)
        sum += k[i];               // char 自动当 int 用，加的就是 ASCII 码
    return sum % N;
    }

    void put(string k,int v){
        int index=hashIndex(k,buckets.size());
        Node* p=buckets[index];
        while(p!=nullptr){
            if(p->key==k){
                p->value=v;
                return;
            }
            p=p->next;
            
        }
       buckets[index] = new Node(k, v,buckets[index]);  
       count++;
       if((double)count/buckets.size()>1.0)
       rehash();
       
    }

    int get(string k){
        int index=hashIndex(k,buckets.size());
         Node* p=buckets[index];
        while(p!=nullptr){
            if(p->key==k){
               return p->value;
            }
            p=p->next;
        }
        return -1;
    }

    void rehash() {
    int newN = buckets.size() * 2;          // 新桶数
    vector<Node*> old = buckets;             // 先把旧桶搬走
    buckets.assign(newN, nullptr);           // 新桶全置空
    count = 0;                               // 重新统计
    for (int i = 0; i < (int)old.size(); i++) {
        for (Node* p = old[i]; p != nullptr; ) {
            Node* nxt = p->next;             // ← 先存下一站
            // 把 p 这个节点【重新插入】到新桶（不算新建节点，用现有节点）
           int idx = hashIndex(p->key, newN);   // 用【新桶数】算下标
           p->next = buckets[idx];              // p 接在原链头前面
           buckets[idx] = p;                    // p 成为新链头
           count++;                             // 你上面把 count 清 0 了，这里要补回来
            p = nxt;
        }
    }
}
};

int main(){
    HashMap h;
h.put("apple", 5);
h.put("ant", 1);
h.put("apple", 9);
// 再加一对字母异位词，必撞同一个桶：
h.put("triangle", 100);
h.put("integral", 200);
cout << h.get("apple") << " " << h.get("ant") << " " << h.get("zzz") << endl;
cout << h.get("triangle") << " " << h.get("integral") << endl;   // 预期 100 200

HashMap z;
for (int i = 0; i < 30; i++) z.put("k" + to_string(i), i);
int miss = 0;
for (int i = 0; i < 30; i++) if (z.get("k" + to_string(i)) != i) miss++;
cout << "miss = " << miss << endl;      // 预期 miss = 0
cout << "buckets = " << z.bucketCount() << endl;   // 扩容后应该 > 10（加个 getter）
}