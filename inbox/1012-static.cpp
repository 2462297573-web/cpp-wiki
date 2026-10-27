#include<iostream>
using namespace std;

int counter(){
    int n=0;
    
    n++;
    return n;
    
}

int main(){
    cout<<counter()<<" ";
    cout<<counter()<<" ";
    cout<<counter()<<" ";
    cout<<counter()<<" ";
    cout<<counter()<<endl;

    return 0;
}