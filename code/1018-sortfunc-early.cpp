//1 2 3 4 5,预计比较4次交换0次。5 4 3 2 1预计比较10次，交换10次
#include<iostream>
#include<vector>
using namespace  std;

void bubbleSort(vector<int> &a){
    int compares=0,swaps=0;
    for(int i=0;(i + 1) < a.size() ;i++){
        bool swapped=false;
        for(int j=0;(j + 1 + i < a.size());j++){
            compares++;
            if(a[j]>a[j+1]){
                swapped=true;
                swaps++;
                int temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
        if(swapped==false)
        break;
    }
    for(int k=0;k<a.size();k++){
        cout<<a[k]<<" ";
    }
    cout<<endl;
    cout<<"you've compared "<<compares<<" times."<<endl;
    cout<<"you've swapped "<<swaps<<" times."<<endl;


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