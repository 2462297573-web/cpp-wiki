#include<iostream>
#include<vector>
using namespace std;


int main(){
    vector<int> numbers;
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        int x;
        cin>>x;
        numbers.push_back(x);
    }
    for(int i=0;i<n;i++){
        cout<<numbers[i]<<" ";
    }
    cout<<endl;


    for (int i = 1; i < n; ++i) {
    int key = numbers[i];
    int j = i - 1;

    while (j >= 0 && numbers[j] > key) {
        swap(numbers[j],numbers[j+1]);// 把 numbers[j] 往右挪一格
        j--;// 然后 j 往左走
    }
    for(int i=0;i<n;i++){
        cout<<numbers[i]<<" ";
    }
    cout<<endl;

     // 把 key 放进空出来的位置
}
}