#include<iostream>
using namespace std;

long long int stairs(int n){
    if(n<0)return 0;
    if(n==0)return 1;
    if(n==1)return 1;
    if(n>=2)return stairs(n-1)+stairs(n-2);
}

int main(){
    int x;
    cout<<"how many stairs?"<<endl;
    cin>>x;
    cout<<"there are "<<stairs(x)<<" ways to go up the stairs"<<endl;
    return 0;
}