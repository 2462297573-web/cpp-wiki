//输入有几个数，这几个数分别是什么。输出这几个数从小到大排序好的序列
//变量为n，vector<int> numbers，循环变量i和j，每轮标定的key
//循环不变量为每轮标定的key，且每轮都把key放到对目前已排序列而言正确的位置
//每轮步骤，先标定key，将key与key前一个数比较，小则前移，大则不动，下一轮key设为已排序列后一个数
//边界测试 假设输入5 54321，应输出12345

#include<iostream>
#include<vector>
using namespace std;


int main(){
    int n;
    cin>>n;
    vector<int> numbers;
    for(int i=0;i<n;i++){
        int x;
        cin>>x;
        numbers.push_back(x);
    }
    for(int i=1;i<n;i++){
        int key=numbers[i];
        int j=i-1;
        while(j>=0&&numbers[j]>key){
            swap(numbers[j],numbers[j+1]);
            j--;
        }

    }
    for(int i=0;i<n;i++){
        cout<<numbers[i]<<" ";
    }
    cout<<endl;
    return 0;
    
}