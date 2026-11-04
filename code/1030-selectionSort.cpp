#include<iostream>
#include<vector>
using namespace std;
void selectionSort(vector<int>& a) {
    int n = a.size();
    int cmp=0,swp=0;
    for (int i = 0; i <n-1; i++) {
        
        int minPos = i;
        for (int j = i+1; j < n; j++) {
            if (a[j] < a[minPos])minPos=j ;
            cmp++;
        }
        swap(a[i], a[minPos]);
        swp++;
    }
    for(int i=0;i<n;i++){
        cout<<a[i]<<" ";
    }
    cout<<endl;
    cout<<cmp<<" "<<swp;
}

int main(){
    vector<int> a;
    for(int i=0;i<5;i++){
        int x;
        cin>>x;
        a.push_back(x);
    }
    selectionSort(a);
}