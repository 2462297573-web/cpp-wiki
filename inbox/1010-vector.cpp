#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n;
    cout<<"how many numbers do you want to print? ";
    cin>>n;
    vector<int> numbers;
    for(int i=0; i<n; i++){
        int x;
        cin>>x;
        if(x%2==0)
        numbers.push_back(x);
    }
    cout<<"you entered "<<n<<" numbers"<<endl;
    cout<<"vector now has "<<numbers.size()<<" numbers"<<endl;
        for(int i=0; i<numbers.size(); i++){
        cout<<numbers[i]<<" ";
    }
    return 0;
}