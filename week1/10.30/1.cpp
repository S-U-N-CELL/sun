#include<iostream>
using namespace std;
int chu(short int x, short int y) 
{
    if (y != 0)
    {
        cout<<x / y;
        return 0;
    }
    else
    {
        cout << -1<< endl;
        return 0;
    }
}