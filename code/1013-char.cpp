#include<iostream>
using namespace std;

void square(int n,int m,char c){
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cout<<c<<" ";
        }
        cout<<endl;
    }
}
int main(){
    int n,m;
    char c;
    cout<<"Enter the number of rows: ";
    cin>>n;
    cout<<"Enter the number of columns: ";
    cin>>m;
    cout<<"Enter the character to use for the square: ";
    cin>>c;
    square(n,m,c);
    return 0;
}