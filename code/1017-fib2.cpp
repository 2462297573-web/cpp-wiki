//预期输入3，输出2；输入2，输出1
#include<iostream>
using namespace std;

long long int fib(int n){
    if(n<=1)return n;
    else{
         long long int f0=0,f1=1;
         long long int f;
        for(int i=2;i<=n;i++){
            f=f0+f1;
            f0=f1;
            f1=f;
           
        }
        return f;
    }
}

int main(){
    int n;
    cin>>n;
    cout<<fib(n)<<endl;

    return 0;
}