#include<iostream>
using namespace std;

struct Node{
    int val;
    Node*next;
    Node(int v,Node* n=nullptr):val(v),next(n){}
};

class LinkedList{
    Node* head;
    public:
    LinkedList():head(nullptr){}
    ~LinkedList(){
        while(head){
            Node* temp=head;
            head=head->next;
            delete temp;
        }
    }

    void push_front(int v){
        Node* prev=new Node(v,head);
        head=prev;
    }


    void push_back(int v) {
    Node* p = new Node(v, nullptr);
    if (head == nullptr) { head = p; return; }   // 空表：成为第一个
    Node* curr = head;
    while (curr->next != nullptr) curr = curr->next;   // 停在【最后一个】
    curr->next = p;                                     // 接上
}
    

    void insert(int i,int v){
        if(i==0){
            Node* prev=new Node(v,head);
            head=prev;
        }
        Node* curr=head;
        for(int j=0;j<i-1;j++){
            curr=curr->next;
            if(curr==nullptr)return;
        }
        Node* temp=curr->next;
        curr->next=new Node(v,temp);
    }

    void erase(int i){
            if(i==0){
            Node* temp=head->next;
            delete head;
            head=temp;
        }
        Node* curr=head;
        for(int j=0;j<i-1;j++){
            curr=curr->next;
        }
        if (curr == nullptr || curr->next == nullptr) return;   // 越界就退出
Node* target = curr->next;
curr->next = target->next;
delete target;
    }

    Node* reverse(){
        if(head==nullptr)return nullptr;
        Node* prev=nullptr;
        Node* curr=head;
        while(curr){
            Node* temp=curr->next;
            curr->next=prev;
            prev=curr;
            curr=temp;
        }
        head=prev;
        return prev;
    }

    void print(){
        if(head==nullptr)return;
        Node* curr=head;
        while(curr){
            cout<<curr->val;
            if(curr->next!=nullptr)cout<<" ";
            curr=curr->next;
        }
        cout<<endl;
    }
};

int main(){
    LinkedList L;
L.push_back(1); L.push_back(2); L.push_back(3);
L.push_front(0);            // 0 1 2 3
L.insert(2, 99);            // 0 1 99 2 3
L.erase(1);                 // 0 99 2 3
L.reverse();                // 3 2 99 0
L.print();
}