#include<iostream>
using namespace std;

long long Factorial(int n){
    if(n==1||n==0){
        return 1;
    }
    else{
        return n*Factorial(n-1);
    }
}

int main(){
    int m;
    cout<<"enter an integer:"<<endl;
    cin>>m;
    cout<<Factorial(m)<<endl;

    return 0;
}