//预期：n=1234 应输出 3.14078，n=10000 应输出 3.14149

#include<iostream>
#include<iomanip>
using namespace std;

int main(){
    int x;
    cin>>x;
    double pi=0;
    int sign=1;
    for(int i=1;i<=x;i++){
        pi+=(4.0/(2*i-1))*sign;
        sign=-sign;
    }
    cout << fixed << setprecision(5) << pi << endl;

    

    return 0;
}