/*
 * 第4讲作业 - 题号 4-19
 * 题目：编写一个名为 CPU 的类，描述一个 CPU 的以下信息：
 *       时钟频率（最大不超过 3000MHz）、字长（32 位或 64 位）、
 *       核数（单核、双核或四核）、是否支持超线程。
 *       各项信息要求使用位域来表示。通过输出 sizeof(CPU) 观察字节数。
 */

#include <iostream>
using namespace std;

class CPU
{
private:
    unsigned int frequency : 12;    // 时钟频率：0~4095，可表示 3000MHz
    unsigned int wordSize   : 1;    // 字长：0 表示 32 位，1 表示 64 位
    unsigned int cores      : 2;    // 核数：0=单核，1=双核，2=四核
    unsigned int hyper      : 1;    // 超线程：0=不支持，1=支持

public:
    CPU(unsigned int f = 0, unsigned int w = 0,
        unsigned int c = 0, unsigned int h = 0)
        : frequency(f), wordSize(w), cores(c), hyper(h) {}

    void show() const
    {
        cout << "时钟频率：" << frequency << " MHz" << endl;
        cout << "字长：" << (wordSize ? 64 : 32) << " 位" << endl;

        const char *coreName[] = {"单核", "双核", "四核", "保留"};
        cout << "核数：" << coreName[cores] << endl;
        cout << "超线程：" << (hyper ? "支持" : "不支持") << endl;
    }
};

int main()
{
    CPU cpu(3000, 1, 2, 1);   // 3000MHz、64 位、四核、支持超线程
    cpu.show();

    cout << "sizeof(CPU) = " << sizeof(CPU) << " 字节" << endl;

    return 0;
}
