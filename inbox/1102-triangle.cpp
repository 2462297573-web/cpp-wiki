#include<iostream>
#include<cmath>
using namespace std;

int main(){
    double a[3];
    cin>>a[0]>>a[1]>>a[2];
   
    const double eps=1e-9;
    
    
    if(!(a[0] + a[1] - a[2] > eps && a[0] + a[2] - a[1] > eps && a[1] + a[2] - a[0] > eps)) {
        cout<<"No";
    }
    else{
        cout<<"Yes"<< " ";
        if(fabs(a[0]-a[1])<eps && fabs(a[1]-a[2])<eps){
            cout<<"Equilateral";
        }
        else if(fabs(a[0]-a[1])<eps || fabs(a[1]-a[2])<eps || fabs(a[0]-a[2])<eps){
            cout<<"Isosceles";
        }
        else{
            cout<<"Scalene";
        }
    }
    return 0;
}