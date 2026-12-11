/*
 * 第6讲作业 - 题号 6-18
 * 题目：下列程序有何问题，请改正；仔细体会使用指针时应避免出现的这个问题。
 *
 * 原程序：
 *   int fn1(){ int *p=new int(5); return *p; }
 *   int main(){ int a=fn1(); cout<<a; return 0; }
 *
 * 问题分析：fn1() 中用 new 申请的动态内存没有 delete，造成内存泄漏。
 * 改正方法：用完后 delete p；或干脆不用动态分配，直接返回数值。
 */

#include <iostream>
using namespace std;

// 改正方案一：保留动态分配，但及时释放
int fn1()
{
    int *p = new int(5);
    int result = *p;
    delete p;           // 释放动态内存，避免内存泄漏
    p = nullptr;        // 置于空指针，避免悬空指针
    return result;
}

// 改正方案二（推荐）：本题无需动态分配，直接返回值
int fn2()
{
    return 5;
}

int main()
{
    int a = fn1();
    cout << "the value of a is:" << a << endl;

    int b = fn2();
    cout << "the value of b is:" << b << endl;

    return 0;
}
