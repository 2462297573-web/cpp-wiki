#include <iostream>
#include <string>
#include <vector>

using namespace std;
struct Student{
    string name;
    int age;
    double score;

};

int main(){
    vector<Student> classList;
    int n;
    cout <<"how many student?"<<endl;
    cin>>n;

    for (int i =0;i<n; i ++){
        Student temp;

        cout <<"enter name "<<endl;
        cin >>temp.name;

        cout <<"enter age "<<endl;
        cin >>temp.age;

        cout <<"enter score "<<endl;
        cin >>temp.score;

        classList.push_back(temp);
    }
    cout <<"\n--- Student List ---"<<endl;
    for(int i=0;i<classList.size();i++){
        cout <<"name:"<< classList[i].name <<",age:"<<classList[i].age <<"score:"<<classList[i].score<<endl;
    }
    return 0;

}