#include<iostream>
using namespace std;

int main(){
    int* p = new int(7);
    cout<<*p<<" "<<p<<endl;
    delete p;
    cout<<p<<endl;
    p = nullptr;
    cout<<p<<endl;
    return 0;
}