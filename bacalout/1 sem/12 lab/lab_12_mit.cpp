#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;

long double func(long double x) //исходная функция
{
    return 0.25*pow(x,3)+x-1.2502;
}

long double iter(long double x) //функция итераций (функция, где мы выразили x)
{
    return 1.2502-0.25*pow(x,3);
}

int main()
{
    long double eps = pow(10,-6);
    long double a=0;
    long double b=2;
    long double x = a;
    long double x1 = 1.2502-0.25*pow(x,3);
    while(abs(x1-x)>=eps)
    {
        x = x1;
        x1 = iter(x);
        cout<<x1<<endl;
    }
    cout << x1;
    return 0;
}
