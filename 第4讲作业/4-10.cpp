/*
 * 第4讲作业 - 题号 4-10
 * 题目：设计"人员"类，包含编号、性别、出生日期、身份证号等属性；
 *       出生日期用内嵌子对象"日期"表示。
 *       要求：构造函数、析构函数、复制构造函数、内联成员函数、
 *             带默认形参值的成员函数、类的组合。
 */

#include <iostream>
#include <string>
using namespace std;

// 日期类：作为"人员"类的内嵌子对象（体现类的组合）
class Date
{
private:
    int year;
    int month;
    int day;

public:
    Date(int y = 2000, int m = 1, int d = 1)   // 带默认形参值的构造函数
        : year(y), month(m), day(d) {}

    void input()
    {
        cin >> year >> month >> day;
    }

    void display() const    // 内联成员函数（类内定义）
    {
        cout << year << "-" << month << "-" << day;
    }
};

// 人员类
class Person
{
private:
    string no;          // 编号
    char gender;        // 性别
    Date birthday;      // 出生日期：内嵌子对象（组合）
    string id;          // 身份证号

public:
    // 构造函数（带默认形参值）
    Person(const string &n = "", char g = 'M',
           const Date &b = Date(), const string &i = "")
        : no(n), gender(g), birthday(b), id(i)
    {
        cout << "调用构造函数 Person()" << endl;
    }

    // 复制构造函数
    Person(const Person &other)
        : no(other.no), gender(other.gender),
          birthday(other.birthday), id(other.id)
    {
        cout << "调用复制构造函数 Person(const Person&)" << endl;
    }

    // 析构函数
    ~Person()
    {
        cout << "调用析构函数 ~Person()" << endl;
    }

    void input()    // 录入人员信息
    {
        cout << "请输入编号：";
        cin >> no;
        cout << "请输入性别(M/F)：";
        cin >> gender;
        cout << "请输入出生日期(年 月 日)：";
        birthday.input();
        cout << "请输入身份证号：";
        cin >> id;
    }

    void display() const    // 显示人员信息
    {
        cout << "编号：" << no << endl;
        cout << "性别：" << gender << endl;
        cout << "出生日期：";
        birthday.display();
        cout << endl;
        cout << "身份证号：" << id << endl;
    }

    void setGender(char g = 'M')    // 带默认形参值的成员函数
    {
        gender = g;
    }
};

int main()
{
    cout << "===== 录入第一位人员 =====" << endl;
    Person p1;
    p1.input();

    cout << "\n===== 显示 p1 =====" << endl;
    p1.display();

    cout << "\n===== 用复制构造函数创建 p2 =====" << endl;
    Person p2(p1);
    p2.display();

    cout << "\n===== 使用带默认形参值的成员函数 =====" << endl;
    p2.setGender();
    p2.display();

    return 0;
}
