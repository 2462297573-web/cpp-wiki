#include<iostream>
#include<algorithm>
using namespace std;

class MyVector{
    private:
    int* data;
    int sz;
    int cap;

    public:
    MyVector(){

        sz = 0;
        cap = 4;
        data = new int[cap];
    }
    explicit MyVector(int n){
        cap = n;
        data = new int[cap];
        sz = 0;
    }
    MyVector(const MyVector& o){
        sz= o.sz;
        cap=o.cap;
        data =new int[cap];
        for(int i=0;i<sz;i++){
            data[i]=o.data[i];
        }
    }
    ~MyVector(){
        delete[] data;
    }
    int size(){
        return sz;
    }
    int capacity(){
        return cap;
    }
    bool empty(){
        return sz==0;
    }
    
    void push_back(int val){
        if(sz==cap){
            cap*=2;
            int* newData = new int[cap];
            for(int i=0;i<sz;i++){
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
        }
        data[sz] = val;
        sz++;
    }
    void pop_back(){
        if(sz==0)return;
        sz--;
    }
    int& operator[](int i) {
        return data[i];
    }
    const int& operator[](int i) const{
        return data[i];
    }

    MyVector& operator=(const MyVector& o) {
    if (this == &o) return *this;     // ③ 自我赋值：直接返回
    delete[] data;                    // ② 还旧的
    sz = o.sz;
    cap = o.cap;
    data = new int[cap];              // ④ 申请新的（不是指过去）
    for (int i = 0; i < sz; i++) data[i] = o.data[i];
    return *this;                     // ① 返回自己
}

    

};

int main(){
    MyVector v;
    for(int i=1;i<=5;i++){
        v.push_back((i*10));
        cout<<"Size: "<<v.size()<<" Capacity: "<<v.capacity()<<endl;
    }

    MyVector a;
    a.push_back(7); a.push_back(8);
    MyVector b = a;            // 拷贝
    b[0] = 99;                 // 改 b 的第 0 个
    cout << a[0] << " " << b[0] << endl;   // 预期：7 99（互不影响）
    cout << a.size() << b.size() << endl;  // 预期：22

    MyVector c;
c.push_back(1);
c = a;              // 拷贝赋值
c[0] = 55;
cout << c[0] << " " << a[0] << endl;   // 预期 55 7（互不影响）
a = a;                                 // 自我赋值，不能崩
cout << a[0] << " " << a.size() << endl;  // 预期 7 2
    return 0;

}