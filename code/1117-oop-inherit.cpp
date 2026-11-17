#include<iostream>
using namespace std;

class Shape {            // 基类：所有图形的共同点
protected:               // ← 派生类能访问，外部不能
    string name;
public:
    Shape(string n) : name(n) {}
    virtual double area() { return 0; }
    string getName() { return name; }
    virtual ~Shape() { cout << "~Shape" << endl; } 
};

class Circle : public Shape {    // Circle 是一种 Shape
    double radius;
public:
    Circle(double r) : Shape("circle"), radius(r) {}   // ← 调用基类构造
    double area() { return 3.14159 * radius * radius; }// area() 自己可以再写一个
    ~Circle() { cout << "~Circle" << endl; }
};

class Rect : public Shape {
    double w, h;
public:
    Rect(double a, double b) : Shape("rect"), w(a), h(b) {}
    double area() { return w * h; }
};

int main(){
    Shape* arr[2];
arr[0] = new Circle(2.0);
arr[1] = new Rect(3.0, 4.0);
for (int i = 0; i < 2; i++)
    cout << arr[i]->getName() << " " << arr[i]->area() << endl;
    Shape* p = new Circle(2.0);
delete p;              // ← 观察打印了什么
}