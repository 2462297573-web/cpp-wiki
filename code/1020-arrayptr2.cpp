#include<iostream>
using namespace std;

void show(int a[4]) {
    cout << "inside: " << sizeof(a) << endl;
    cout << sizeof(a) / sizeof(a[0]) << endl;   // 先猜会打几
    a[0] = 100;                                  // 改函数里的 a[0]
}
int sumArray(int* p, int n) {
    int sum=0;
    for(int i=0;i<n;i++){
        sum=sum+*(p+i);
    }
    return sum;
}

int main(){
    int arr[4] = {10, 20, 30, 40};


cout << "outside: " << sizeof(arr) << endl;   // ①
cout<<sumArray(arr,4)<<endl;
show(arr);                                     // ② 函数里打印 sizeof(a)

cout << &arr[0] << endl;                       // ③
cout << &arr[1] << endl;                       // ④
cout << &arr[2] << endl;                       // ⑤
cout << (arr + 1) << endl;                     // ⑥

return 0;
}