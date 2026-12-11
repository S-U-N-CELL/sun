/*
 * 第7讲作业 - 题号 7-11
 * 题目：定义一个基类 BaseClass，从它派生出 DerivedClass，
 *       BaseClass 有成员函数 fn1()、fn2()，DerivedClass 也有成员函数 fn1()、fn2()，
 *       在主函数中声明一个 DerivedClass 的对象，
 *       分别用 DerivedClass 的对象以及 BaseClass 和 DerivedClass 的指针
 *       来调用 fn1()、fn2()，观察运行结果。
 */

#include <iostream>
using namespace std;

class BaseClass
{
public:
    void fn1()
    {
        cout << "BaseClass::fn1()" << endl;
    }

    void fn2()
    {
        cout << "BaseClass::fn2()" << endl;
    }
};

class DerivedClass : public BaseClass
{
public:
    void fn1()
    {
        cout << "DerivedClass::fn1()" << endl;
    }

    void fn2()
    {
        cout << "DerivedClass::fn2()" << endl;
    }
};

int main()
{
    DerivedClass obj;

    cout << "--- 用 DerivedClass 对象调用 ---" << endl;
    obj.fn1();
    obj.fn2();

    DerivedClass *pd = &obj;
    cout << "\n--- 用 DerivedClass 指针调用 ---" << endl;
    pd->fn1();
    pd->fn2();

    BaseClass *pb = &obj;
    cout << "\n--- 用 BaseClass 指针调用 ---" << endl;
    pb->fn1();
    pb->fn2();

    cout << "\n说明：fn1()、fn2() 未声明为虚函数，"
         << "通过基类指针调用时只能访问基类版本的函数。" << endl;

    return 0;
}
