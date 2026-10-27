//读到ctrl+z，预期：输出1 2 3 4 5，输出结果1 2 3 4 5，sum：15，average：3,there are 2 numbers above average.
#include<iostream>
#include<vector>
using namespace std;

int main(){
    vector<double> numbers;
    double x;
    double sum=0;
    while(cin>>x){
        numbers.push_back(x);
        sum=sum+x;
    }
    

    for(int i=0;i<numbers.size();i++){
        cout<<numbers[i]<<" ";
    }
    cout<<endl;
    cout<<"sum: "<<sum<<endl;
    double average;
    if(numbers.size()!=0){
    average=(sum/numbers.size());
    cout<<"average: "<<average<<endl;
    }
    else cout<<"there's no number in the vector.";
    
    cout<<"numbers above average: ";
    int counter=0;
    if(numbers.size()!=0){
    for(int i=0;i<numbers.size();i++){
        if(numbers[i]>average){
            cout<<numbers[i]<<" ";
            counter++;
    }
  }    

}
else cout<<"there are no number in the vector"<<endl;
cout<<endl;
    cout<<"there are "<<counter<<" numbers above average."<<endl;

    return 0;
}