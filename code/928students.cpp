#include<iostream>
#include<fstream>
#include<vector>
#include<string>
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
            cout<<"can't find the file!"<<endl;}
if (inputFile) {
    Student temp;
    while (inputFile >> temp.name >> temp.age >> temp.score) {
        classList.push_back(temp);
    }
    inputFile.close();
    cout << "已加载 " << classList.size() << " 条学生数据。" << endl;
}

    cout<<"当前有"<<classList.size()<<"个学生"<<endl;
    for(int i=0;i<classList.size();i++){
        cout<<classList[i].name<<" "<<classList[i].age<<" "<<classList[i].score<<endl;
    }

    int choice;

    while(true){

        cout<<"\n===== 学生管理系统 ====="<<endl;
        cout<<"1.添加学生"<<endl;
        cout<<"2.查看所有学生"<<endl;
        cout<<"3.查找学生"<<endl;
        cout<<"4.删除学生"<<endl;
        cout<<"0.退出"<<endl;
        cout<<"请输入你的选择"<<endl;

        cin >>choice;

        switch(choice){
            case 1:{
                Student temp;
                cout<<"name:"<<endl;
                cin>>temp.name;
                cout<<"age:"<<endl;
                cin>>temp.age;
                cout<<"score"<<endl;
                cin>>temp.score;

                classList.push_back(temp);

                cout<<"input successfully!";
                ofstream outputFile("student.txt");
                for (int i = 0; i < classList.size(); i++) {
                outputFile << classList[i].name << " "<< classList[i].age <<" " << classList[i].score << endl;
}
                outputFile.close();

                break;
            }
            case 2:{
                if(classList.empty()){
                    cout<<"无学生数据"<<endl;
                    break;
                }
                else{
                    cout<<"\n =====Student List====="<<endl;
                    for(int i=0;i<classList.size();i++){
                        cout<<"Student"<< i+1 <<endl;
                        cout<<"name:"<<classList[i].name<<endl;
                        cout<<"age:"<<classList[i].age<<endl;
                        cout<<"score:"<<classList[i].score<<endl;
                    }

                }

                break;
            }
            case 3:{
                string targetname;
                cout<<"请输入想要寻找的学生的姓名"<<endl;
                cin>>targetname;

                bool found=false;
                for(int i=0;i<classList.size();i++){
                    if(classList[i].name==targetname){
                        cout<<"找到了！你要找的学生是："<<targetname<<endl;
                        cout<<"age:"<<classList[i].age<<endl;
                        cout<<"score:"<<classList[i].score<<endl;

                        found=true;

                        break;

                    }
                  }
                  if(found==false){
                    cout<<"未找到你要的学生！"<<endl;

                }
                break;

            }
            case 4: {
                string deleteName;
                cout << "请输入你要删除的学生名: ";
                cin >> deleteName;

                int targetIndex = -1; // 用来记录找到的学生在 vector 中的下标

                for (int i = 0; i < classList.size(); i++) {
                        if (classList[i].name == deleteName) {
                        targetIndex = i; // 记录下标
                        break;           // 找到了就立刻跳出循环
                     }
                 }

                     // 如果循环结束后 targetIndex 还是 -1，说明没找到
                        if (targetIndex == -1) {
                           cout << "未找到你要的学生！" << endl;
                           break; // 直接跳出 switch，后面的确认逻辑就不执行了
                     }

                     // 找到了，询问确认
                      cout << "找到了学生：" << classList[targetIndex].name << endl;
                      cout << "确认删除请输入1, 取消请输入0: ";
                      int a;
                      cin >> a;

                    if (a == 1) {
                    // 用 targetIndex 来删除，就不会有作用域的问题了
                        classList.erase(classList.begin() + targetIndex);
                        cout << "已经删除了！" << endl;
                     } 
                     else if (a == 0) {
                       cout << "已经取消删除。" << endl;
                     } 
                     else {
                        cout << "输入无效，请重新选择。" << endl;
                        ofstream outputFile("student.txt");
                        for (int i = 0; i < classList.size(); i++) {
                        outputFile << classList[i].name << " "<< classList[i].age << " "  << classList[i].score << endl;
                     }
                      outputFile.close();
                 }

            break; 
         }
            case 0:{
                cout<<"see you next time!"<<endl;
                return 0;
            }
            default:{
                cout<<"无效，请更新输入"<<endl;

                break;
            }
        }
    }
    return 0;
}