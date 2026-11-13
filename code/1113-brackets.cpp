#include<iostream>
#include<cassert>
#include<string>
#include<cctype>
using namespace std;

template<typename T>
class Stack{
    T data[100];
    int top;

    public:
    Stack():top(0){}
    void push(T v){
        assert(top<100);
        data[top++]=v;
    }
    void pop(){
        if(empty())return;
        top--;
    }
    T peek()const{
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
bool isValid(string s) {
        Stack<char> st;
        for(char c:s){
            if(isspace(c))continue;
            if(c=='('||c=='['||c=='{'){
                st.push(c);
            }
            else{
                if(st.empty())return false;
                char top=st.peek();
                if(c==')'&&top=='(')st.pop();
                else if(c==']'&&top=='[')st.pop();
                else if(c=='}'&&top=='{')st.pop();
                else return false;
            }
            
        }
        return st.empty();
    }

int main(){
    Stack<int>  si;
    si.push(1); si.push(2);
    cout << si.peek() << " " << si.size() << endl;   // 2 2

    Stack<char> sc;
    sc.push('(');
    cout << sc.peek() << " " << sc.size() << endl;   // ( 1

    string a;
    getline(cin,a);
    cout<<isValid(a)?"yes":"no";
    return 0;
    
}