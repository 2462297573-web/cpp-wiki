#include<iostream>
using namespace std;

void setTo99(int* p){
    *p=99;
}


int main(){
    int a=10;
    cout<<a<<endl;
    cout<<&a<<endl;
    int* p=&a;
    cout<<p<<endl;
    cout<<*p<<endl;
    setTo99(&a);
    cout<<a<<endl;

return 0;
}