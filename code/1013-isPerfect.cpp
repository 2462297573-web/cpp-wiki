#include<iostream>
using namespace std;

bool isPerfect(int n){
    int sum=0;
    for(int i=1;i<n/2+1;i++){
        if(n%i==0){
            sum+=i;
        }
    }
    if(sum==n){
        return true;
    }
    else{
        return false;
    }

}

int main(){
    int i=1;
    for(;i<1000;i++){
        if(isPerfect(i)){
            cout<<i<<" ";
        }
  

    }
    return 0;
}