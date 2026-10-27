#include<iostream>
using namespace std;

void triple(int p){
    p=p*3;
    cout<<p<<endl;
}
void tripleRef(int &x){
    x=x*3;
    cout<<x<<endl;
}

int main(){
    int n;
    cin>>n;
    triple(n);
    tripleRef(n);

    return 0;
    
}