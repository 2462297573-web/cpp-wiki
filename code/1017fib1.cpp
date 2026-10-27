//预期输入3，输出2；输入2，输出1
#include<iostream>
using namespace std;

long long int fib(int n){
    if(n<=1){
        return n;
    }
    else{
        return fib(n-1)+fib(n-2);
    }
}

int main(){
    int n;
    cin>>n;
    cout<<fib(n)<<endl;

    return 0;
}