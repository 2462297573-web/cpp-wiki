#include<iostream>
using namespace std;

void pascalTriangle(int n){
    int arr[20][20]={0};
    for(int i=0;i<n;i++){
        arr[i][0]=1;
        arr[i][i]=1;

        for(int j=1;j<i;j++){
            arr[i][j]=arr[i-1][j-1]+arr[i-1][j];
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            cout<<arr[i][j];
            if(j!=i)cout<<" ";
        }
        cout<<endl;
    }
}

int main() {
    int n;
    cout << "Input n: ";
    while (cin >> n) {
        if (n >= 1 && n <= 20) {
            break; 
        } 
        else {
            cout << "Error: n must be between 1 and 20. Please input again: ";
        }
    }
    pascalTriangle(n);

    return 0;
}