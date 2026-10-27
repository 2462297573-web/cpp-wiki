#include<iostream>
using namespace std;

int main(){
    int a[5];
    for(int i=0;i<5;i++) cin>>a[i];
    for(int k=0;k<4;k++) {
        for(int j=0;j<4-k;j++){
            if(a[j]>a[j+1]){
                int temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
        cout<<"第"<<k+1<<"趟: ";
        for(int i=0;i<5;i++) cout<<a[i]<<" ";
    }

    // 走一趟：这里你写
    return 0;
}