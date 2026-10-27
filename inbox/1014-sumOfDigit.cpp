#include<iostream>
using namespace std;

void turn( int x){
    int res,des=0;
    while(x!=0){
        res=x%10;
        x=x/10;
        des=des*10+res;
        

    }
  
    cout<<des<<endl;
    

}
int main(){
    int n;
    cout<<"please input a integer: "<<endl;
    cin>>n;
    
    turn(n);

    return 0;
}