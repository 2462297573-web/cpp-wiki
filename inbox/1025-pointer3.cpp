#include <iostream>
using namespace std;

void show(int arr[],int n) {
    cout << sizeof(arr) << '\n';
    cout << sizeof(arr[0]) << '\n';
    cout << arr[1] << '\n';
    cout << sizeof(arr) / sizeof(arr[0]) << '\n';
    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

int main() {
    int a[5] = {10, 20, 30, 40, 50};
    cout << sizeof(a) << '\n';
    show(a,sizeof(a)/sizeof(a[0]));
}
//先不要运行，预测四行输出，重点回答：