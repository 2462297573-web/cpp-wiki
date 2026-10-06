#include<iostream>
#include<fstream>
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

    ifstream inputFile("student.txt");

    if(!inputFile){
        cout<<"can't find the file!"<<endl;
        return 0;

    }
    Student temp;
    while(inputFile>>temp.name>>temp.age>>temp.score){
        classList.push_back(temp);
    }
    inputFile.close();

    cout<<"读取成功！当前有"<<classList.size()<<"个学生"<<endl;
    for(int i=0;i<classList.size();i++){
        cout<<classList[i].name<<" "<<classList[i].age<<" "<<classList[i].score<<endl;
    }
    return 0;
    
}