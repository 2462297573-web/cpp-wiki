//预期 ，n = 1、2、3、10，预期分别是 1、2、3、89
#include<iostream>
using namespace std;

int stairs(int n){

    if(n<0)return 0;
    if(n==0)return 1;
    if(n==1)return 1;
    int steps,step0=1,step1=1;
    if(n>=2){
        for(int i=2;i<=n;i++){
          steps=step0+step1;
          step0=step1;
          step1=steps;
        }
        return steps;
    }
}


int main(){
    int m;
    cout<<"how many stairs"<<endl;
    cin>>m;
    cout<<"it has "<<stairs(m)<<" ways to go up."<<endl;

    return 0;
}