#include<algorithm>
#include<numeric>
#include<vector>
#include<iostream>
using namespace std;
vector<int> v={5,2,8,1,9,4};
int main(){
    sort(v.begin(),v.end(),[](int a,int b){return a>b;});
    for_each(v.begin(),v.end(),[](int x){cout<<x<<" ";});
    cout<<endl;
    cout<<endl;
    auto it =find_if(v.begin(),v.end(),[](int x){return x>5;});
    if(it!=v.end())cout<<*it<<endl;

    int even=count_if(v.begin(),v.end(),[](int x){return x%2==0;});
    cout<<even<<endl;
    int sum=accumulate(v.begin(),v.end(),0);
    cout<<sum<<endl;
    auto mx=max_element(v.begin(),v.end());
    cout<<*mx<<endl;

    for_each(v.begin(),v.end(),[](int x){cout<<x*x<<" ";});
    cout<<endl;

    int sum2 = 0;
for_each(v.begin(), v.end(), [&sum2](int x) { sum2 += x * x; });
cout << "sum = " << sum2 << endl;      // 271
    

}