#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"how many circles do you want to run?"<<endl;
    cin>>n;
    for(int i=1;i<=n;i++){
        
        if(i==4){
            cout<<"its rainy,stop the circle"<<endl;
            continue;
        }
        if(i==8){
            cout<<"its dark,stop the circle"<<endl;
            break;
        }
        cout<<"this is circle"<<i<<endl;
    }
    cout<<"end of the program"<<endl;
    return 0;
}