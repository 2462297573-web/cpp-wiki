#include<iostream>
using namespace std;

void bump(int &x){ x = x + 1; }
int main(){
    int k;
    cin>>k;
    bump(k);
    cout<<k;
}