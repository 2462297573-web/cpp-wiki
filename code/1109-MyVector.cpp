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
    MyVector(int n){
        cap = n;
        data = new int[cap];
        sz = 0;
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
    int operator[](int i){
        return data[i];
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

};

int main(){
    MyVector v;
    for(int i=1;i<=5;i++){
        v.push_back((i*10));
        cout<<"Size: "<<v.size()<<" Capacity: "<<v.capacity()<<endl;
    }
    return 0;

}