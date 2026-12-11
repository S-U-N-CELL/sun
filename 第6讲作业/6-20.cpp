/*
 * 第6讲作业 - 题号 6-20
 * 题目：实现一个名为 SimpleCircle 的简单圆类。其数据成员 int *itsRadius
 *       为一个指向其半径值的指针，存放其半径值。
 *       设计数据成员的各种操作，给出这个类的完整实现并测试这个类。
 */

#include <iostream>
using namespace std;

const double PI = 3.141592653589793;

class SimpleCircle
{
private:
    int *itsRadius;     // 指向半径值的指针

public:
    // 构造函数：动态分配半径
    SimpleCircle(int r = 0)
    {
        itsRadius = new int(r);
    }

    // 复制构造函数：深拷贝
    SimpleCircle(const SimpleCircle &other)
    {
        itsRadius = new int(*other.itsRadius);
    }

    // 赋值运算符：深拷贝，避免浅拷贝导致的重复释放
    SimpleCircle &operator=(const SimpleCircle &other)
    {
        if (this != &other)
            *itsRadius = *other.itsRadius;
        return *this;
    }

    // 析构函数：释放动态内存
    ~SimpleCircle()
    {
        delete itsRadius;
        itsRadius = nullptr;
    }

    // 各种操作
    void setRadius(int r)
    {
        *itsRadius = r;
    }

    int getRadius() const
    {
        return *itsRadius;
    }

    double getArea() const
    {
        return PI * (*itsRadius) * (*itsRadius);
    }

    void show() const
    {
        cout << "半径 = " << *itsRadius << ", 面积 = " << getArea() << endl;
    }
};

int main()
{
    SimpleCircle c1(3);
    cout << "c1: "; c1.show();

    SimpleCircle c2(c1);        // 复制构造（深拷贝）
    cout << "c2: "; c2.show();

    c2.setRadius(5);
    cout << "修改 c2 半径后：";
    cout << "c1: "; c1.show();
    cout << "c2: "; c2.show();

    c1 = c2;                // 赋值运算符
    cout << "c1 = c2 后：";
    cout << "c1: "; c1.show();

    return 0;
}
