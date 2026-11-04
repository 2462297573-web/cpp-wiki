#include<iostream>
using namespace std;

int gdcLoop(int a,int b){
    while(b!=0){
        int r=a%b;
        a=b;
        b=r;
    }
    return a;
}

int main(){
    int a,b;
    cin>>a>>b;
    cout<<gdcLoop(a,b);

    return 0;
}