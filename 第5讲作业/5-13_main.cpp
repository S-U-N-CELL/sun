/*
 * 第5讲作业 - 题号 5-13（主函数文件）
 * 类的定义与实现见 5-13.h；本文件实现 main() 函数进行测试。
 */

#include "5-13.h"

int main()
{
    X x(0);
    Y y;
    Z z;

    cout << "初始值：";
    x.show();

    y.g(&x);    // i 加 1
    cout << "调用 Y::g 后（+1）：";
    x.show();

    z.f(&x);    // i 加 5
    cout << "调用 Z::f 后（+5）：";
    x.show();

    h(&x);      // i 加 10
    cout << "调用 h 后（+10）：";
    x.show();

    return 0;
}
