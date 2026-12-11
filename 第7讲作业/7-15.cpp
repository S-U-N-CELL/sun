/*
 * 第7讲作业 - 题号 7-15
 * 题目：下面的程序能得到预期的结果吗？如何避免类似问题的发生？
 *
 * 原程序的问题：
 *   Derived 多重继承自 Base1、Base2，Base2 子对象在 Derived 中是有偏移量的。
 *   先把 Derived* 转成 void*（丢失类型与偏移信息），再用 static_cast 转成
 *   Base2*，编译器不会做偏移调整，pb 实际仍指向对象起始处，pb->y 读到错误数据。
 *   另外 delete pb 也不正确（Base2 无虚析构函数，且指针不是 new 返回的原始地址）。
 *
 * 避免方法：
 *   1. 不要经 void* 中转，用派生类指针直接向基类指针隐式转换，编译器自动调整偏移；
 *   2. 若基类有虚析构函数，可通过基类指针安全删除派生类对象。
 */

#include <iostream>
using namespace std;

struct Base1
{
    int x;
    virtual ~Base1() {}     // 加虚析构函数，便于安全删除
};

struct Base2
{
    float y;
    virtual ~Base2() {}
};

struct Derived : Base1, Base2 {};

int main()
{
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;

    // 正确做法：直接隐式转换，编译器自动完成 Base2 子对象的偏移调整
    Base2 *pb = pd;

    cout << "pd->y = " << pd->y << endl;
    cout << "pb->y = " << pb->y << endl;

    // 正确做法：通过带虚析构的基类指针删除，或直接用 pd 删除
    delete pd;
    pd = nullptr;

    return 0;
}
