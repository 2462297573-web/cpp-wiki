#include<iostream>
#include<cassert>
using namespace std;

class Queue{
    int data[100];
    int front;
    int rear;
    int count;

    public:
    Queue():front(0),rear(0),count(0){}

    void push(int v){
        assert(!(count==100));
        data[rear]=v;
        rear=(rear+1)%100;
        count++;
    }

    void pop(){
        if(count==0)return;
        front=(front+1)%100;
        count--;
    }
    int getFront() const{
        return data[front];
    }
    bool empty() const{
        return count==0;
    }
    int size() const{
        return count;
    }

    void printAll(){
        for(int i=0;i<count;i++){
            cout<<data[(front+i)%100]<<" ";
        }
        cout<<endl;

    }

};

int main(){
    Queue q;
q.push(1); q.push(2); q.push(3);
cout << q.getFront() << " " << q.size() << endl;   // 1 3
q.pop();
cout << q.getFront() << " " << q.size() << endl;   // 2 2
// 关键测试：装满 → 出几个 → 再入 → 验证循环没丢数据

Queue q2;
for (int i = 0; i < 100; i++) q2.push(i);   // 装满
cout << q2.size() << " " << q2.getFront() << endl;   // 100 0
for (int i = 0; i < 99; i++) q2.pop();      // 出队 99 个
q2.push(999);                                // ← 假溢出测试：这时 rear 要绕回 0
cout << q2.getFront() << " " << q2.size() << endl;   // 99 2
q2.printAll();                               // 预期：99 999

Queue q3;
q3.pop(); q3.pop();          // 不能崩
cout << q3.empty() << " " << q3.size() << endl;  // 1 0

return 0;
}
