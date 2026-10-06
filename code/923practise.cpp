#include <iostream>
#include<string>
#include<vector>
using namespace std;

struct Student{
    string name;
    int age;
    double score;
};

int main(){
    vector<Student> classList;
    int n;
    cout<<"how many students?"<<endl;
    cin >>n;
    
    for(int i=0;i<n;i++){
        Student temp;
        cout<<"name:"<<endl;
        cin>>temp.name;
        cout<<"age:"<<endl;
        cin>>temp.age;
        cout<<"score:"<<endl;
        cin>>temp.score;

        classList.push_back(temp);

    }
    cout<<" ---student list--- "<<endl;
    for(int i =0;i<n;i++){
        cout<<classList[i].name<<" "<<classList[i].age<<" "<<classList[i].score<<endl;
    }
    return 0;
}