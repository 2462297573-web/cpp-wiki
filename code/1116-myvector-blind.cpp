#include<iostream>
#include<algorithm>
using namespace std;

template<typename T>
class MyVector{
    private:
    T* data;
    int sz;
    int cap;

    public:
    MyVector(){
        sz = 0;
        cap = 4;
        data = new T[cap];
    }
    explicit MyVector(int n){
        cap = n;
        data = new T[cap];
        sz = 0;
    }
    MyVector(const MyVector& v){
        sz= v.sz;
        cap=v.cap;
        data =new T[cap];
        for(int i=0;i<sz;i++){
            data[i]=v.data[i];
        }
    }
    ~MyVector(){
        delete[] data;
    }
    int size()const{
        return sz;
    }
    int capacity()const{
        return cap;
    }
    bool empty()const{
        return sz==0;
    }
    
    void grow(){
         cap *= 2;
        T* newData = new T[cap];
        for (int i = 0; i < sz; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
    }
    void push_back(T val){
        if(sz==cap){
            grow();
        }
        data[sz] = val;
        sz++;
    }
    void push_front(T val){
        if(sz==cap){
             grow();
        }
        for(int i=sz;i>0;i--){
            data[i]=data[i-1];
        }
        data[0]=val;
        sz++;
    }
    void pop_back(){
        if(sz==0)return;
        sz--;
    }
    T& operator[](int i) {
        return data[i];
    }
    const T& operator[](int i) const{
        return data[i];
    }    

    MyVector& operator=(const MyVector& v){
        if((this==&v))return *this;
        delete[]data;
        sz=v.sz;
        cap=v.cap;
        data=new T[cap];
        for(int i=0;i<sz;i++)data[i]=v.data[i];
        return *this;
    }
};


int main(){
    MyVector<int>n;
    n.push_back(1);n.push_back(2);n.push_back(3);n.push_back(4);n.push_back(5);
    cout<<n.capacity()<<" "<<n.size();
    cout<<endl;

    MyVector<int> a, b;
a.push_back(1); a.push_back(2);
b.push_back(9);
b = a;              // 拷贝赋值
b[0] = 77;          // 改 b 的
cout << a[0] << " " << b[0] << endl;   // 预期 1 77（互不影响）
a = a;                                 // 自我赋值，不能崩
cout << a.size() << endl;              // 2
    return 0;
    
}
