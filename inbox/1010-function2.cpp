#include<iostream>
using namespace std;
bool isEven(int x){
    return (x%2==0);
        
    
}

int main(){
    int n;
    cout<<"please input a number,and i will tell you if it's even: ";
    cin>>n;
    if(isEven(n)){
        cout<<n<<" is even"<<endl;
    }
    else{
        cout<<n<<" is not even"<<endl;
    }
    return 0;
}