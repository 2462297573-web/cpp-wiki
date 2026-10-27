#include<iostream>
using namespace std;

int main(){
    int n=100;
    do{
        if((n%3==2)&&(n%5==3)&&(n%7==2)){
            cout<<n<<" ";
            
        }
        n++;
    }while(n<200);
    return 0; 
}