#include<iostream>
using namespace std;

int main(){
    int a[8] = {1,2,3,4,5,6,7,8};

    cout << "a[8] = " << a[8] << endl;
    a[8] = 999;
    cout << "写完之后 a[8] = " << a[8] << endl;
    cout << "程序还活着" << endl;
    return 0;
}