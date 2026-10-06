#include <iostream>
using namespace std;

int main() {
    int choice;
    cout << "请输入 1、2 或 3：";
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "你选了可乐" << endl;
            break;  // 重要！每个 case 后面通常都要加 break
        case 2:
            cout << "你选了雪碧" << endl;
            break;
        case 3:
            cout << "你选了芬达" << endl;
            break;
        default:  // 相当于 else，处理所有不匹配的情况
            cout << "输入错误，没有这个选项" << endl;
    }

    return 0;
}