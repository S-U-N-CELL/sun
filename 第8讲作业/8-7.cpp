/*
 * 第8讲作业 - 题号 8-7
 * 题目：对类 Point 重载 "++"（自增）、"--"（自减）运算符，
 *       要求同时重载前缀和后缀的形式。
 */

#include <iostream>
using namespace std;

class Point
{
private:
    int x;
    int y;

public:
    Point(int px = 0, int py = 0) : x(px), y(py) {}

    // 前缀 ++：先自增后返回引用
    Point &operator++()
    {
        ++x;
        ++y;
        return *this;
    }

    // 后缀 ++：返回自增前的临时值（用 int 参数区分）
    Point operator++(int)
    {
        Point temp(*this);
        ++x;
        ++y;
        return temp;
    }

    // 前缀 --
    Point &operator--()
    {
        --x;
        --y;
        return *this;
    }

    // 后缀 --
    Point operator--(int)
    {
        Point temp(*this);
        --x;
        --y;
        return temp;
    }

    void show() const
    {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

int main()
{
    Point p(1, 2);

    cout << "初始值："; p.show();

    cout << "前缀 ++p："; (++p).show();
    cout << "此时 p：";   p.show();

    cout << "后缀 p++："; (p++).show();
    cout << "此时 p：";   p.show();

    cout << "前缀 --p："; (--p).show();
    cout << "此时 p：";   p.show();

    cout << "后缀 p--："; (p--).show();
    cout << "此时 p：";   p.show();

    return 0;
}
