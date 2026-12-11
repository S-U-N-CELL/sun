/*
 * 第5讲作业 - 题号 5-13（类定义与实现文件）
 * 题目：定义类 X、Y、Z，函数 h(X*)，满足：
 *       - 类 X 有私有成员 i；
 *       - Y 的成员函数 g(X*) 是 X 的友元函数，实现对 X 的成员 i 加 1；
 *       - 类 Z 是类 X 的友元类，其成员函数 f(X*) 实现对 X 的成员 i 加 5；
 *       - 函数 h(X*) 是 X 的友元函数，实现对 X 的成员 i 加 10。
 *       在一个文件（本文件）中定义和实现类，在另一个文件（5-13_main.cpp）中实现 main() 函数。
 */

#ifndef HOMEWORK_5_13_H
#define HOMEWORK_5_13_H

#include <iostream>
using namespace std;

class X;    // 前向声明

class Y
{
public:
    void g(X *px);   // X 的友元函数，实现放到 X 定义之后
};

class X
{
private:
    int i;

public:
    X(int value = 0) : i(value) {}

    // 友元声明
    friend void Y::g(X *px);   // 友元成员函数
    friend class Z;            // 友元类
    friend void h(X *px);      // 友元函数

    int getI() const
    {
        return i;
    }

    void show() const
    {
        cout << "X::i = " << i << endl;
    }
};

// Y 的成员函数 g：X 的友元，可访问私有成员 i
inline void Y::g(X *px)
{
    px->i += 1;
}

// 友元类 Z
class Z
{
public:
    void f(X *px)
    {
        px->i += 5;
    }
};

// 友元函数 h
inline void h(X *px)
{
    px->i += 10;
}

#endif
