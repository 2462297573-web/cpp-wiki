#include<iostream>
using namespace std;

int main(){
    int arr[4] ={10 ,20 ,30 ,40};
    cout<< arr <<endl;
    cout<< &arr[0] <<endl;
    cout<< *arr <<endl;
    cout<< *(arr+1) <<endl;
    cout<< sizeof(arr) <<endl;

    int* p =arr;
    cout<< sizeof(p) <<endl;
    cout<< p[2] <<endl;
    cout<< *(p+3) <<endl;

    return 0;
}