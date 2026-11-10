#include<iostream>
using namespace std;
void multiplyMatrice(int a[][10],int b[][10],int c[][10],int r1,int c1,int r2,int c2){
    for (int i = 0; i < r1; i++)
    for (int j = 0; j < c2; j++) {
        c[i][j] = 0;                            
    for (int k = 0; k < c1; k++) {           
    c[i][j] += a[i][k] * b[k][j]; }      
    }
    cout<<"The product C =A * B is:"<<endl;
    for(int i=0;i<r1;i++){
        for(int j=0;j<c2;j++){
            cout<<c[i][j]<<" ";
        }
        cout<<endl;
    }
}
int main(){
    int a[10][10],b[10][10],c[10][10];
    int r1,c1,r2,c2;
    cout<<"Input m n:";
    cin>>r1>>c1;
    cout<<"Input matrix A:";
    for(int i=0;i<r1;i++){
        for(int j=0;j<c1;j++){
            cin>>a[i][j];
        }
    }
    cout<<endl;
    cout<<"Input n p:";
    cin>>r2>>c2;
    if(c1!=r2){
        cout<<"Cannot multipy";
        return 0;
    }
     cout<<"Input matrix B:";
    for(int i=0;i<r2;i++){
        for(int j=0;j<c2;j++){
            cin>>b[i][j];
        }
    }
    cout<<endl;
    multiplyMatrice(a,b,c,r1,c1,r2,c2);
    return 0;
}