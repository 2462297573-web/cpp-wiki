#include <iostream>
#include <string>
using namespace std;

// 定义一个名为 Student 的类（注意这里用的是 class 而不是 struct）
class Student {
public:  // 这是访问权限，先记住：不加这句，类里面的东西外面看不见
    // 1. 属性（数据），和 struct 一样
    string name;
    int age;
    double score;
    Student():name(""),age(0),score(0){
        
    }

     Student(string n, int a, double s) {
        name = n;
        age = a;
        score = s;
        cout << "（系统提示：一个叫 " << name << " 的学生对象被创建了！）" << endl;
    }

     // 2. 方法（行为），就是写在类里面的函数！
    void printInfo() {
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

   


    // 再添加一个方法：判断是否及格
   
// 注意！类定义结束也必须加分号

int main() {
    // 造一个学生对象（和 struct 一样）
    Student s1("小明", 18, 85.5); 
    Student s2("小红", 19, 92.0);
    Student s3;
    s3.printInfo();

    s1.printInfo();
    s2.printInfo();
    s1.checkPass();
    s2.checkPass();


    return 0;
}
