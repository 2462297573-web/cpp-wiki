#include<stdexcept>
#include<iostream>
using namespace std;

void f(){
    throw std::out_of_range("下标越界");
}


class MyVector {
    int data[10]; int sz;
public:
    MyVector() : sz(0) {}
    void push_back(int v) { data[sz++] = v; }
    int& at(int i) {
        if(i<0||i>=sz){
           throw std::out_of_range("下标越界");
}
        else{
            return data[i];
        }
    }
};

int main(){
    MyVector v;
    v.push_back(1);v.push_back(2);
    try{
        cout<<v.at(0)<<endl;
        cout<<v.at(5)<<endl;
        cout<<"不会执行"<<endl;
    }
    catch(const std::out_of_range& e){
    cout<<"捕获："<<e.what()<<endl;
}

try {
    int x = stoi("abc");
    cout << x << endl;
} catch (const std::invalid_argument& e) {
    cout << "解析失败：" << e.what() << endl;
}
}