#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Student {
private:
     string name;
     int age;
     double score;
public:  // 这是访问权限，先记住：不加这句，类里面的东西外面看不见
    // 1. 属性（数据），和 struct 一样
    string getName()  const { return name; }
    int getAge() const { return age; }
    double getScore() const { return score; }

     Student(string n, int a, double s) {
        name = n;
        age = a;
        score = s;
        cout << "（系统提示：一个叫 " << name << " 的学生对象被创建了！）" << endl;
    }
    void printInfo() const {
        cout << "姓名: " << name << ", 年龄: " << age << ", 分数: " << score << endl;
    }
   
     void checkPass() {
        if (score >= 60) {
            cout << name << " 及格了！" << endl;
        } else {
            cout << name << " 挂科了..." << endl;
        }
    }
};
void findInfo(vector<Student>& students) {
        cout << "请输入要查看的学生姓名：";
            string name;
            cin >> name;
            bool found = false;
            for (int i = 0; i < students.size(); ++i) {
                if (students[i].getName() == name) {
                    students[i].printInfo();
                    found = true;
                    break;
                }
            }
            if(found) {
                cout << "学生信息已显示。" << endl;
                cout<<endl;
            } else {
                cout << "未找到该学生信息。" << endl;
            }
    }

void deleteInfo(vector<Student>& students){
            cout<<"请输入要删除的学生姓名：";
            string name;
            cin >> name;
            bool found = false;
            for (int i = 0; i < students.size(); ++i) {
                if (students[i].getName() == name) {
                    students.erase(students.begin() + i);
                    found = true;
                    cout << "学生信息已删除。" << endl;
                    break;
                }
            }
            if (!found) {
                cout << "未找到该学生信息。" << endl;
            }
}

void printAllStudents(vector<Student>& students) {
    if(students.empty()) {
        cout << "没有学生信息。" << endl;
    } else {
        cout << "所有学生信息如下：" << endl;
        for (auto& student : students) {
            student.printInfo();
        }
    }
}

void sortByScore(vector<Student>& students) {
    if(students.empty()) {
        cout<<"没有学生信息"<<endl;
    }
    else{
        
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return a.getScore() > b.getScore(); // 按分数从高到低排序
        });
        cout << "按成绩排序后的学生信息如下：" << endl;
        for (auto& student : students) {
            student.printInfo();
        }    
    }
}
    

    // 再添加一个方法：判断是否及格
   
// 注意！类定义结束也必须加分号

int main() {
    vector<Student> students; 
    cout<<"欢迎来到学生管理系统！"<<endl;
   while(true){
    cout<<"1. 添加学生信息"<<endl;
    cout<<"2. 查看一位学生的信息"<<endl;
    cout<<"3.删除一位学生信息"<<endl;
    cout<<"4.查看所有学生信息"<<endl;
    cout<<"5.按成绩排序"<<endl;
    cout<<"6.退出系统"<<endl;
    cout<<"---------------------"<<endl;
    cout<<"请输入你的选择："<<endl;
    int choice;
    cin >> choice;
    switch(choice) {
        case 1: {
            string name;
            int age;
            double score;
            cout << "请输入学生姓名：";
            cin >> name;
            cout << "请输入学生年龄：";
            cin >> age;
            cout << "请输入学生分数：";
            cin >> score;
            Student student(name, age, score);
            students.push_back(student);
            student.printInfo();
            break;
        }
        case 2: {
            findInfo(students);
            break;
        }
        case 3: {
           deleteInfo(students);
            break;
        }
        case 4: {
           printAllStudents(students) ;
            break;
        }
        case 5:{
            sortByScore(students) ;
            break;
        }
        case 6:{
            cout<<"退出系统"<<endl;
            return 0;
        }
        default:
            cout << "无效的选择，请重新输入。" << endl;
    }
   }

    return 0;
}