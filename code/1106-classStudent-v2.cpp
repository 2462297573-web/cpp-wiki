#include <iostream>
#include <string>
#include <unordered_map> // 新增：字典头文件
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
    }
    void printInfo() const {
        cout << "姓名: " << name << ", 年龄: " << age << ", 分数: " << score << endl;
    }
};

// 保存到文件
void saveToFile(const unordered_map<string, Student>& students) {
    ofstream out("StudentAccount.txt");
    if (!out) {
        cout << "[错误] 无法写入 StudentAccount.txt" << endl;
        return;
    }
    // 遍历字典：pair.first 是名字，pair.second 是学生对象
    for (const auto& pair : students) {
        out << pair.second.getName() << " " << pair.second.getAge() << " " << pair.second.getScore() << endl;
    }
}

// 从文件加载
void loadFromFile(unordered_map<string, Student>& students) {
    ifstream in("StudentAccount.txt");
    if (!in) {
        cout << "[提示] 没找到 StudentAccount.txt，按空名单开始" << endl;
        return;
    }
    string name;
    int age;
    double score;
    while (in >> name >> age >> score) {
        // 直接把学生塞进字典，用名字作为 Key
        students[name] = Student(name, age, score);
    }
    cout << "[debug] 加载了 " << students.size() << " 个学生" << endl;
}

// 查找（极速版）
void findInfo(const unordered_map<string, Student>& students) {
    cout << "请输入要查看的学生姓名：";
    string name;
    cin >> name;
    
    // 直接去字典里找
    auto it = students.find(name);
    if (it != students.end()) {
        it->second.printInfo();
        cout << "学生信息已显示。" << endl;
    } else {
        cout << "未找到该学生信息。" << endl;
    }
}

// 删除（极速版）
void deleteInfo(unordered_map<string, Student>& students) {
    cout << "请输入要删除的学生姓名：";
    string name;
    cin >> name;
    
    // erase 会返回删除了几个，删了 1 个说明找到了
    if (students.erase(name) > 0) {
        cout << "学生信息已删除。" << endl;
    } else {
        cout << "未找到该学生信息。" << endl;
    }
}

// 打印全部
void printAllStudents(const unordered_map<string, Student>& students) {
    if (students.empty()) {
        cout << "没有学生信息。" << endl;
    } else {
        cout << "所有学生信息如下：" << endl;
        for (const auto& pair : students) {
            pair.second.printInfo();
        }
    }
}

// 按成绩排序（字典不能直接排，得中转一下）
void sortByScore(const unordered_map<string, Student>& students) {
    if (students.empty()) {
        cout << "没有学生信息" << endl;
        return;
    }
    
    // 1. 把字典里的学生倒进一个临时 vector 里
    vector<Student> tempVec;
    for (const auto& pair : students) {
        tempVec.push_back(pair.second);
    }
    
    // 2. 用之前的 Lambda 表达式排序
    sort(tempVec.begin(), tempVec.end(), [](const Student& a, const Student& b) {
        return a.getScore() > b.getScore(); 
    });
    
    // 3. 打印
    cout << "按成绩排序后的学生信息如下：" << endl;
    for (const auto& student : tempVec) {
        student.printInfo();
    }    
}

void checkPass(const unordered_map<string, Student>& students) {
    cout << "请输入要查看的学生姓名：";
    string name;
    cin >> name;
    
    auto it = students.find(name);
    if (it != students.end()) {
        it->second.printInfo();
        if (it->second.getScore() >= 60) {
            cout << name << " 及格了！" << endl;
        } else {
            cout << name << " 挂科了..." << endl;
        }
    } else {
        cout << "未找到该学生信息。" << endl;
    }
}

void calculateAverageScore(const unordered_map<string, Student>& students) {
    if (students.empty()) {
        cout << "没有学生信息，无法计算平均分。" << endl;
        return;
    }
    double totalScore = 0;
    for (const auto& pair : students) {
        totalScore += pair.second.getScore();
    }
    double averageScore = totalScore / students.size();
    cout << "班级平均分为: " << averageScore << endl;
}

void calculatePassRate(const unordered_map<string, Student>& students) {
    if (students.empty()) {
        cout << "没有学生信息，无法计算及格率。" << endl;
        return;
    }
    int passCount = 0;
    int totalCount = students.size();
    for (const auto& pair : students) {
        if (pair.second.getScore() >= 60) {
            passCount++;
        }
    }
    double passRate = static_cast<double>(passCount) / totalCount * 100;
    cout << "班级及格率为: " << passRate << "%" << endl;
}

int main() {
    // 核心改变：使用字典
    unordered_map<string, Student> students; 
    loadFromFile(students);  
    cout<<"数据已从文件加载"<<endl;
    cout<<"欢迎来到学生管理系统！"<<endl;
    
    
    while(true){
        cout << "1. 添加学生信息" << endl;
        cout << "2. 查看一位学生的信息" << endl;
        cout << "3. 删除一位学生信息" << endl;
        cout << "4. 查看所有学生信息" << endl;
        cout << "5. 按成绩排序" << endl;
        cout << "6. 查看学生是否及格" << endl;
        cout << "7. 查询班级平均分" << endl;
        cout << "8. 查询班级及格率" << endl;
        cout << "9. 退出系统" << endl;
        cout << "请输入你的选择：" << endl;
        // ... 打印菜单 ...
        int choice;
        cin >> choice;
        if (cin.fail()) {              
            cin.clear();               
            cin.ignore(10000, '\n');   
            cout << "请输入数字！" << endl;
            continue;
        }
        switch(choice) {
            

            case 1: {
                string name;
                int age;
                double score;
                cout << "请输入学生姓名："; cin >> name;
                
                // 【新增逻辑】如果字典里已经有这个名字，不允许重复添加
                if (students.find(name) != students.end()) {
                    cout << "该学生已存在！" << endl;
                    break;
                }
                
                cout << "请输入学生年龄："; cin >> age;
                cout << "请输入学生分数："; cin >> score;
                
                // 直接把对象放进字典
                students[name] = Student(name, age, score);
                cout << "添加成功！" << endl;
                saveToFile(students); 
                break;
            }
            case 2: findInfo(students); break;
            case 3: deleteInfo(students); saveToFile(students); break;
            case 4: printAllStudents(students); break;
            case 5: sortByScore(students); break;
            case 6: checkPass(students); break;
            case 7: calculateAverageScore(students); break;
            case 8: calculatePassRate(students); break;
            case 9: {
                saveToFile(students);  
                cout<<"退出系统"<<endl;
                return 0;
            }
            default: cout << "无效的选择，请重新输入。" << endl;
        }
    }
    return 0;
}