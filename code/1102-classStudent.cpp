#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

class Student {
private:
     string name;
     int age;
     double score;
public:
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
   
    
};
void saveToFile(const vector<Student>& students) {
    ofstream out("StudentAccount.txt");          // 打开（默认会清空原内容）
    if (!out) {
    cout << "[错误] 无法写入 StudentAccount.txt" << endl;
    return;
}
    for (const auto& student : students) {
        out << student.getName() << " " << student.getAge() << " " << student.getScore() << endl;
    }
}

void loadFromFile(vector<Student>& students) {
    ifstream in("StudentAccount.txt");
    if (!in) {                       // 等价于 if (!in.is_open())
        cout << "[提示] 没找到 StudentAccount.txt，按空名单开始" << endl;
        return;                      // 直接返回，students 保持空
    }
    string name;
    int age;
    double score;
    while (getline(in, name)) {     // 读到文件结尾自动停
        in >> age >> score;
        in.ignore(); // 忽略换行符
        students.push_back(Student(name, age, score));
    }
    cout << "[debug] 加载了 " << students.size() << " 个学生" << endl;
}


void findInfo(vector<Student>& students) {
        cout << "请输入要查看的学生姓名：";
            string name;
            getline(cin, name);  // 读取整行，包括空格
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
            getline(cin, name);  // 读取整行，包括空格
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

 void checkPass(vector<Student>& students) {
         cout << "请输入要查看的学生姓名：";
            string name;
            getline(cin, name);  // 读取整行，包括空格
            bool found = false;
            int j;
            for (int i = 0; i < students.size(); ++i) {
                if (students[i].getName() == name) {
                    students[i].printInfo();
                    found = true;
                    j = i;
                    break;
                }
            }
            if(found) {
        if (students[j].getScore() >= 60) {
            cout << name << " 及格了！" << endl;
        } else {
            cout << name << " 挂科了..." << endl;
        }
    }
    else {
        cout << "未找到该学生信息。" << endl;
    }
}
    
void calculateAverageScore(vector<Student>& students) {
    if(students.empty()) {
        cout << "没有学生信息，无法计算平均分。" << endl;
    } else {
        double totalScore = 0;
        for (auto& student : students) {
            totalScore += student.getScore();
        }
        double averageScore = totalScore / students.size();
        cout << "班级平均分为: " << averageScore << endl;
    }
}

void calculatePassRate(vector<Student>& students) {
    if(students.empty()) {
        cout<<"没有学生信息，无法计算及格率。" << endl;
    }
    else{
        int passCount =0;
        int totalCount = students.size();
        for (auto& student : students) {
            if (student.getScore() >= 60) {
                passCount++;
            }
        }
        double passRate = static_cast<double>(passCount) / totalCount * 100;
        cout << "班级及格率为: " << passRate << "%" << endl;
    }
}

int main() {
    vector<Student> students; 
    loadFromFile(students);  // 从文件加载学生信息
    cout<<"数据已从文件加载"<<endl;
    cout<<"欢迎来到学生管理系统！"<<endl;
   while(true){
    cout<<"1. 添加学生信息"<<endl;
    cout<<"2. 查看一位学生的信息"<<endl;
    cout<<"3.删除一位学生信息"<<endl;
    cout<<"4.查看所有学生信息"<<endl;
    cout<<"5.按成绩排序"<<endl;
    cout<<"6.查看学生是否及格"<<endl;
    cout<<"7.查询班级平均分"<<endl;
    cout<<"8.查询班级及格率"<<endl;
    cout<<"9.退出系统"<<endl;
    cout<<"---------------------"<<endl;
    cout<<"请输入你的选择："<<endl;
    int choice;
    cin >> choice;
if (cin.fail()) {              // 上面这次读失败了
    cin.clear();               // 清掉错误状态
    cin.ignore(10000, '\n');   // 丢掉这一行剩下的内容
    cout << "请输入数字！" << endl;
    continue;
}
    switch(choice) {
        case 1: {
            string name;
            int age;
            double score;
            cout << "请输入学生姓名：";
            getline(cin, name);  // 读取整行，包括空格
            cout << "请输入学生年龄：";
            cin >> age;
            cout << "请输入学生分数：";
            cin >> score;
            Student student(name, age, score);
            students.push_back(student);
            student.printInfo();
            saveToFile(students); 
            break;
        }
        case 2: {
            findInfo(students);
            break;
        }
        case 3: {
           deleteInfo(students);
           saveToFile(students); 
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
            checkPass(students);
            break;
        }
        case 7:{
            calculateAverageScore(students);
            break;
        }
        case 8:{
            calculatePassRate(students);
            break;
        }
        case 9:{
            cout<<"数据已保存到文件"<<endl;
            saveToFile(students);  // 保存学生信息到文件
            cout<<"退出系统"<<endl;
            return 0;
        }
        default:
            cout << "无效的选择，请重新输入。" << endl;
    }
   }

    return 0;
}