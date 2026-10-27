#include<iostream>
using namespace std;

int hanoi(int n){
    int step=1;
    for(int i=0;i<n;i++){
        step=step*2;
    }
    step=step-1;
    return step;
}

int main(){
    int m;
    cout<<"how many plates are there?"<<endl;
    cin>>m;
    cout<<"it will take "<<hanoi(m)<<" steps to move the plates from A to C."<<endl;

    return 0;
}