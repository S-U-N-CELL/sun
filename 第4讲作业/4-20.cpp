/*
 * 第4讲作业 - 题号 4-20
 * 题目：定义一个复数类 Complex，使得下面的代码能够工作：
 *       Complex c1(3,5);    // 用复数 3+5i 初始化 c1
 *       Complex c2=4.5;     // 用实数 4.5 初始化 c2
 *       c1.add(c2);         // 将 c1 和 c2 相加，结果保存在 c1 中
 *       c1.show();          // 将 c1 输出（结果应为 7.5+5i）
 */

#include <iostream>
using namespace std;

class Complex
{
private:
    double real;
    double imag;

public:
    // 构造函数：一个参数时 imag 默认为 0，支持 Complex c2 = 4.5
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    void add(const Complex &c)
    {
        real += c.real;
        imag += c.imag;
    }

    void show() const
    {
        cout << real;
        if (imag >= 0)
            cout << "+";
        cout << imag << "i" << endl;
    }
};

int main()
{
    Complex c1(3, 5);    // 用复数 3+5i 初始化 c1
    Complex c2 = 4.5;    // 用实数 4.5 初始化 c2

    cout << "c1 = "; c1.show();
    cout << "c2 = "; c2.show();

    c1.add(c2);          // 将 c1 和 c2 相加，结果保存在 c1 中

    cout << "c1 + c2 = "; c1.show();

    return 0;
}
