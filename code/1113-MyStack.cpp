#include<iostream>
#include<cassert>
using namespace std;

class Stack{
    int data[100];
    int top;

    public:
    Stack():top(0){}
    void push(int v){
        assert(top<100);
        data[top++]=v;
    }
    void pop(){
        if(empty())return;
        top--;
    }
    int peek()const{
        assert(!empty());
        return data[top-1];
    }
    bool empty()const{
        return top==0;
    }
    int size()const{
        return top;
    }
};

int main(){
    Stack s;
s.push(1); s.push(2); s.push(3);
cout << s.size() << " " << s.peek() << endl;   // 3 3
s.pop();
cout << s.peek() << " " << s.empty() << endl;  // 2 0
s.pop(); s.pop(); s.pop();                     // 空栈再 pop 不能崩
cout << s.empty() << " " << s.size() << endl;  // 1 0

return 0;
}