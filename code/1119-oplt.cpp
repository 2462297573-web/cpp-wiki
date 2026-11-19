#include<iostream>
#include<string>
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
   
template <typename T>
ostream& operator<<(ostream& os, const MyVector<T>& v) {
    os<<"[";
    for(int i=0;i<v.size();i++){
        os<<v[i];
        if(i!=v.size()-1)os<<", ";
    }
    os<<"] (size="<<v.size()<<", capacity="<<v.capacity()<<")";
    return os;
}

class Counter{
    int count;
    static int total;
    public:
    Counter():count(0){}
    void inc(){
        count++;
        total++;
    }
    int get()const{
        return count;
    }
    static int getTotal(){
        return total;
    }
};
int Counter::total=0;

ostream& operator<<(ostream& os,const Counter& c){
    os<<"Counter("<<c.get()<<")";
    return os;
}

int main() {
    Counter c;
    c.inc(); c.inc();
    cout << c << endl;          // 预期：Counter(2)
    

    MyVector<int> vi;
vi.push_back(1); vi.push_back(2); vi.push_back(3);
cout << vi << endl;        // [1, 2, 3] (size=3, cap=4)

MyVector<string> vs;       // 需要 #include <string>
vs.push_back("a"); vs.push_back("b");
cout << vs << endl;        // [a, b] (size=2, cap=4)

return 0;
}