/*
 * 第4讲作业 - 题号 4-12
 * 题目：定义一个 DataType（数据类型）类，能处理字符型、整型、
 *       浮点型三种数据，给出其构造函数。
 */

#include <iostream>
using namespace std;

enum DataKind { CHAR_KIND, INT_KIND, DOUBLE_KIND };

class DataType
{
private:
    union
    {
        char cValue;
        int iValue;
        double dValue;
    } data;
    DataKind kind;

public:
    DataType(char c) : kind(CHAR_KIND)
    {
        data.cValue = c;
    }

    DataType(int i) : kind(INT_KIND)
    {
        data.iValue = i;
    }

    DataType(double d) : kind(DOUBLE_KIND)
    {
        data.dValue = d;
    }

    void show() const
    {
        switch (kind)
        {
        case CHAR_KIND:
            cout << "字符型(char): " << data.cValue << endl;
            break;
        case INT_KIND:
            cout << "整型(int): " << data.iValue << endl;
            break;
        case DOUBLE_KIND:
            cout << "浮点型(double): " << data.dValue << endl;
            break;
        }
    }
};

int main()
{
    DataType a('A');
    DataType b(100);
    DataType c(3.14);

    a.show();
    b.show();
    c.show();

    return 0;
}
