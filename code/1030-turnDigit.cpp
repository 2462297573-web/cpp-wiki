#include<iostream>
using namespace std;

int turn(int x,int des=0){
    int last;
    if(x==0)return des;
    if(x!=0){
       last = x % 10;
        return turn(x / 10, des * 10 + last);
    }
    return des;
    

}
int main(){
    int n;
    cout<<"please input a integer: "<<endl;
    cin>>n;
    
    cout<<turn(n)<<endl;
    cout << turn(7631) << endl;   // 预期 1367
cout << turn(1234) << endl;   // 预期 4321

    return 0;
}