#include<iostream>
using namespace std;

struct Node {
    string key;
    int value;
    Node* next;
    Node(string k, int v, Node* n = nullptr) : key(k), value(v), next(n) {}
};

class HashMap {
    Node* buckets[10];        // 10 个格子，每个挂一条链
public:
    HashMap(){ for (int i = 0; i < 10; i++) buckets[i] = nullptr; };                // 全部置 nullptr
    
    int hashIndex(string k){
        int sum = 0;
    for (int i = 0; i < (int)k.size(); i++)
        sum += k[i];               // char 自动当 int 用，加的就是 ASCII 码
    return sum % 10;
    }
    void put(string k,int v){
        int index=hashIndex(k);
        Node* p=buckets[index];
        while(p!=nullptr){
            if(p->key==k){
                p->value=v;
                return;
            }
            p=p->next;
            
        }
       buckets[index] = new Node(k, v);  
       buckets[index]->value=v;
       buckets[index]->key=k;
    }
    int get(string k){
        int index=hashIndex(k);
         Node* p=buckets[index];
        while(p!=nullptr){
            if(p->key==k){
               return p->value;
            }
            p=p->next;
        }
        return -1;
    }
};

int main(){
    HashMap h;
h.put("apple", 5);
h.put("ant", 1);
h.put("apple", 9);          // 覆盖
cout << h.get("apple") << " " << h.get("ant") << " " << h.get("zzz") << endl;
// 预期：9 1 -1
}