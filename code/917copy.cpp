#include<iostream>
using namespace std;

void changeCopy(int x){
    x= 999;
}

void changeReal(int &x){
    x = 999;
}

int main(){
    int a =10;
    int b =20;

    changeCopy(a);
    cout << "调用 changeCopy 后 a = " << a << endl;

    changeReal(b);
    cout << "调用 changeReal 后 b = " << b << endl;

    return 0;
}