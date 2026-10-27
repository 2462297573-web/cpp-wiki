#include<iostream>
#include<vector>
using namespace std;

int main(){
    int index1=0,index2=-1;
    int n;
    cin>>n;
    vector<int> numbers;
    
    for(int i=0;i<n;i++){
        int x;
        cin>>x;
        numbers.push_back(x);
        
             
            if(i){
            if(numbers[i]>numbers[index1]){
                index2=index1;
                index1=i;

        }else if(numbers[i]<numbers[index1]){
            if(index2==-1||numbers[i]>numbers[index2]){
            index2=i;
        }
    }
      }
        
    }
    cout<<index2<<endl;

    return 0;

}