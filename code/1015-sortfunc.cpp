#include<iostream>
#include<vector>
using namespace  std;

void bubbleSort(vector<int> a,int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-1-i;j++){
            if(a[j]>a[j+1]){
                int temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
    }
    for(int k=0;k<n;k++){
        cout<<a[k]<<" ";
    }
    cout<<endl;


}

int main(){
    int n;
    cout<<"how many numbers do you want to print? ";
    cin>>n;
    vector<int> numbers;
    for(int i=0; i<n; i++){
        int x;
        cin>>x;
        numbers.push_back(x);
    }
    bubbleSort(numbers,n);
    return 0;
}
