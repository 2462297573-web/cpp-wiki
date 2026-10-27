#include<iostream>
using namespace std;

int main(){
    int a[5];
    for(int i=0;i<5;i++)cin>>a[i];
    for(int k=0;k<4;k++){
        for(int j=0;j<4-k;j++){
            if(a[j]>a[j+1]){}
        }
    }
for(int i=0;i<5;i++)cout<<a[i]<<" ";

return 0;
}