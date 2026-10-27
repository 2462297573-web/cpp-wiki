#include<iostream>
#include<string>
#include<vector>
using namespace std;

struct Student{
    string name;
    int age;
    double score;
};

int main(){
    vector<Student> students;
    int n;
    cout << "Enter the number of students: ";
    cin >> n;
    cout<< "Enter the name, age, and score of each student:"<<endl;
    for(int i=0;i<n;i++){
        Student temp;
        cout<<"Student "<<(i+1)<<": ";
        cin >> temp.name >> temp.age >> temp.score;
        students.push_back(temp);
    }
    cout<<"you have entered "<<students.size()<<" students."<<endl;
    cout<<"---Student List---"<<endl;
    for(int i=0;i<n;i++){
        cout<<"student"<<(i+1)<<":"<<"name: "<<students[i].name<<", "<<"age: "<<students[i].age<<", "<<"score: "<<students[i].score<<endl;
    }
    return 0;
}