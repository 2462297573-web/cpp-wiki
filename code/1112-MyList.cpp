#include<iostream>
using namespace std;

struct Node{
        int val;
        Node* next;
        Node(int v,Node* n=nullptr):val(v),next(n){}
    };

class LinkedList{
    Node* head;

    public:
    LinkedList():head(nullptr){};
    ~LinkedList() {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}
    void push_front(int v){
        Node* front=new Node(v,head);
        head=front;
    }
    void push_back(int v){
         if (head == nullptr) { head = new Node(v); return; }   // 空链表
         Node* curr = head;
         while (curr->next != nullptr) curr = curr->next;       // 停在最后一个
         curr->next = new Node(v);
    }
    void insert(int i,int v){
        if (i == 0) { push_front(v); return; }        // 头插
        Node* curr = head;
        for (int k = 0; k < i - 1 && curr != nullptr; k++) curr = curr->next;
        if (curr == nullptr) return;                   // 越界
        curr->next = new Node(v, curr->next);          // 一行搞定
    }
    void erase(int i){
        if (i == 0) {                          // 删头
        if (!head) return;
        Node* t = head; head = head->next; delete t; return;
        }
        Node* curr = head;
        for (int k = 0; k < i - 1 && curr; k++) curr = curr->next;
        if (!curr || !curr->next) return;      // 越界
        Node* target = curr->next;
        curr->next = target->next;
        delete target;                          // 记得还内存
    }
    void reverse(){
        Node* prev = nullptr;
        Node* curr = head;
        while (curr != nullptr) {
        Node* temp = curr->next;   // ① 先存下一站（不存就丢了）
        curr->next = prev;         // ② 掉头
        prev = curr;               // ③ prev 前进
        curr = temp;               // ④ curr 前进
        }
        head = prev;  
    }
    void print(){
        Node* curr=head;
        while(curr!=nullptr){
            cout<<curr->val<<" ";
            curr=curr->next;
        }
    }
};

int main() {
    LinkedList L;
L.push_back(1); L.push_back(2); L.push_back(3);   // 1 2 3
L.push_front(0);                                   // 0 1 2 3
L.insert(2, 99);                                   // 0 1 99 2 3
L.erase(1);                                        // 0 99 2 3
L.reverse();                                       // 3 2 99 0
L.print();  

LinkedList e;                 // ① 空链表
e.print(); cout << "空表打完\n";
e.erase(0); e.erase(5);       // ② 空表上删 → 不能崩
e.insert(0, 7); e.print();    // ③ 空表头插 → 7
LinkedList f; f.push_back(1); f.erase(0); f.print();  // ④ 删唯一节点

return 0;

}