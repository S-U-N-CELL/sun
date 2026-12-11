/*
 * 第7讲作业 - 题号 7-5
 * 题目：定义一个基类 Shape，在此基础上派生出 Rectangle 和 Circle，
 *       二者带有 getArea() 函数计算对象的面积。
 *       使用 Rectangle 类创建一个派生类 Square()。
 *       请自行完善各类的数据成员和成员函数以及主函数测试语句。
 */

#include <iostream>
using namespace std;

const double PI = 3.141592653589793;

// 基类 Shape
class Shape
{
public:
    virtual double getArea() const = 0;     // 纯虚函数：计算面积
    virtual void show() const = 0;          // 显示信息
    virtual ~Shape() {}                     // 虚析构函数
};

// 派生类 Rectangle
class Rectangle : public Shape
{
protected:
    double width;
    double height;

public:
    Rectangle(double w = 0, double h = 0) : width(w), height(h) {}

    double getArea() const
    {
        return width * height;
    }

    void show() const
    {
        cout << "Rectangle(" << width << ", " << height << ")";
    }
};

// 派生类 Circle
class Circle : public Shape
{
private:
    double radius;

public:
    Circle(double r = 0) : radius(r) {}

    double getArea() const
    {
        return PI * radius * radius;
    }

    void show() const
    {
        cout << "Circle(r=" << radius << ")";
    }
};

// Rectangle 的派生类 Square
class Square : public Rectangle
{
public:
    Square(double side = 0) : Rectangle(side, side) {}

    void show() const
    {
        cout << "Square(side=" << width << ")";
    }
};

int main()
{
    Rectangle rect(4, 5);
    Circle circle(2);
    Square square(3);

    Shape *shapes[] = {&rect, &circle, &square};
    for (int i = 0; i < 3; ++i)
    {
        shapes[i]->show();
        cout << " 面积 = " << shapes[i]->getArea() << endl;
    }

    return 0;
}
