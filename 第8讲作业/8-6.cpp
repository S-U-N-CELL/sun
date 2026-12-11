/*
 * 第8讲作业 - 题号 8-6
 * 题目：请编写一个抽象类 Shape，在此基础上派生出类 Rectangle 和 Circle，
 *       二者都有计算对象面积的函数 getArea()、计算对象周长的函数 getPerim()。
 * 说明：请自行完善主函数测试代码。
 */

#include <iostream>
using namespace std;

const double PI = 3.141592653589793;

// 抽象类 Shape
class Shape
{
public:
    virtual double getArea() const = 0;     // 纯虚函数：面积
    virtual double getPerim() const = 0;    // 纯虚函数：周长
    virtual void show() const = 0;
    virtual ~Shape() {}
};

// 派生类 Rectangle
class Rectangle : public Shape
{
private:
    double width;
    double height;

public:
    Rectangle(double w = 0, double h = 0) : width(w), height(h) {}

    double getArea() const
    {
        return width * height;
    }

    double getPerim() const
    {
        return 2 * (width + height);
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

    double getPerim() const
    {
        return 2 * PI * radius;
    }

    void show() const
    {
        cout << "Circle(r=" << radius << ")";
    }
};

int main()
{
    Rectangle rect(4, 5);
    Circle circle(2);

    Shape *shapes[] = {&rect, &circle};
    for (int i = 0; i < 2; ++i)
    {
        shapes[i]->show();
        cout << " 面积 = " << shapes[i]->getArea()
             << ", 周长 = " << shapes[i]->getPerim() << endl;
    }

    return 0;
}
