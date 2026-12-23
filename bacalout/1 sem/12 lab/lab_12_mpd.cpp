#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;

long double func(long double x)//наша функция
{
    return (0.25*(pow(x,3))+x-1.2502);
}

long double del(long double a,long double b)//функция метода половинного деления
{
    long double eps = pow(10,-6);

    if (eps>=abs(a-b))
    {
        cout<<b<<endl;
        return b;
    }
    else 
    {
        if ((func(a)*func((a+b)/2))<0) {b=(a+b)/2; return del(a,b);}
        a=(a+b)/2;
        return del(a,b);
    }
}
int main()
{
    cout<<del(0,2);
    return 0;
}