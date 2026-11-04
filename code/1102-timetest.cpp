#include<iostream>
#include<ctime>
using namespace std;
long long ops = 0;  


    long long f1(int n) { long long s=0; for(int i=0;i<n;i++) {s+=i;ops++;} return s; }              // O(n)
long long f2(int n) { long long s=0; for(int i=0;i<n;i++) for(int j=0;j<n;j++){ s++;ops++;} return s; }  // O(n²)
int f3(int n) { int c=0,l=0,r=n; while(l<r){ int m=(l+r)/2; c++; r=m; ops++;} return c; }      // O(log n)

int main(){
    clock_t start = clock();
    int n=40000;
    ops=0;
    f1(n);
    double ms = (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
cout << ms << " ms" << endl;
start = clock();
cout << "f1=" << ops << endl;
ops=0;
    f2(n);
    ms = (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
cout << ms << " ms" << endl;
start = clock();
cout << "f2=" << ops << endl;
ops=0;  
    f3(n);
    ms = (double)(clock() - start) / CLOCKS_PER_SEC * 1000.0;
cout << ms << " ms" << endl;
cout << "f3=" << ops << endl;

    return 0;
}