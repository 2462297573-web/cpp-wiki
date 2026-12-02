#include<stdexcept>
#include<string>
#include<cassert>
#include<iostream>
using namespace std;

void f(){
    throw std::out_of_range("下标越界");
}


class MyVector {
    int data[10]; int sz;
public:
    MyVector() : sz(0) {}
    void push_back(int v) { data[sz+=2] = v; }
    int& at(int i) {
        if(i<0||i>=sz){
           throw std::out_of_range("下标越界");
}
        else{
            return data[i];
        }
    }
    int size() const { return sz; }
};
void test_empty() {
    MyVector v;
    assert(v.size() == 0);
    cout << "[PASS] 新建为空" << endl;
}

void test_push_and_at() {
    MyVector v;
    v.push_back(1); v.push_back(2);
    assert(v.size() == 2);
    assert(v.at(0) == 1);
    cout << "[PASS] push + at" << endl;
}

void test_at_out_of_range() {
    MyVector v;
    v.push_back(1);
    try { v.at(99); assert(false); }              // 没抛 = 行为错
    catch (const std::out_of_range&) { }
    cout << "[PASS] at 越界抛异常" << endl;
}

int main() {
    test_empty();
    test_push_and_at();
    test_at_out_of_range();
    cout << "全部通过" << endl;
}