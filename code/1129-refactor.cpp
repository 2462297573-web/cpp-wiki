#include<algorithm>
#include<numeric>
#include<vector>
#include<iostream>
using namespace std;

int main(){
    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());
    sort(v.begin(),v.end(),[](int a,int b){return a>b;});
    int sum=accumulate(v.begin(),v.end(),0);
    for_each(v.begin(),v.end(),[](int x){cout<<x<<" ";});
        cout<<endl;
    cout<<"sum= "<<sum<<endl;


    return 0;
}