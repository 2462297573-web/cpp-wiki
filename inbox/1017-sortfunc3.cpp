#include<iostream>
#include<vector>
using namespace  std;

void bubbleSort(vector<int> &a){
    for(int i=0;(i + 1) < a.size() ;i++){
        for(int j=0;(j + 1 + i < a.size());j++){
            if(a[j]>a[j+1]){
                int temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
    }
    for(int k=0;k<a.size();k++){
        cout<<a[k]<<" ";
    }
    cout<<endl;


}

int main(){
   vector<int> numbers;
   int x;
   while(cin>>x){
        numbers.push_back(x);
    }
    bubbleSort(numbers);
    return 0;
}