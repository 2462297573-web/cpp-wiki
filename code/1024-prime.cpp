#include<iostream>
using namespace std;

int main(){
    int n;
    cin>>n;
    bool isPrime=true;
    if(n<=1)cout<<"no"<<endl;
    else {
        for(int i=2;i<=n/i;i++){
            if(n%i==0){
                isPrime=false;
                break;
            }
        }
        if(isPrime)cout<<"yes"<<endl;
    else cout<<"no"<<endl;
    }
    

    return 0;
        
}