#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;
void umfunc(int course = 1, double rating = 5.0, const char name[15] = "Иванов")//функция по умолчанию
{
    cout << "Фамилия: " << name << ' ';
    cout << "Курс: " << course << ' ';
    cout << "Рейтинг: " << rating << endl;
}

int maxel(int count, ...)//функция максимального элемента на чётном месте
{
    long long* p = (long long*)&count;
    int m = 0;

    for (int i = 0; i < count; ++i)
    {
        ++p;
        if ((i + 1) % 2 == 0)
        {
            int v = (int)(*p);
            if (v > m) m = v;
        }
    }
    return m;
}
void sort(int m[], int n)//перегруженная функция для целочисленных чисел
{
    for(int i = 0; i < n; ++i)
    {
        for(int j = n-1; j > i; --j)
        {
            if(m[j-1] > m[j]){int temp = m[j]; m[j] = m[j-1]; m[j-1] = temp;}
        }
    }
}
void sort(double m[], int n)//перегруженна функция для вещественных чисел
{
    for(int i = 0; i < n; ++i)
    {
        for(int j = n-1; j > i; --j)
        {
            if(m[j-1] > m[j]){double temp = m[j]; m[j] = m[j-1]; m[j-1] = temp;}
        }
    }
}


template <class T>
void show(T m[], int n)// шаблонная функция
{
    for (int i = 0; i < n; ++i)
    {
        cout << m[i] << ' ';
    }
    cout << endl;
}

int main()
{
    setlocale(LC_ALL,".UTF-8");
    int course = 2;
    double rating = 4.5;
    char name[15] = "Мочалов";
    umfunc(course, rating, name);
    umfunc(course);
    umfunc();
    
    
    cout<<maxel(4,1,2,3,4)<<endl;
    cout<<maxel(7,11,0,5,8,2,3,10)<<endl;

   int n = 5;
    int a[n];
    double b[n];
    cout << "Введите целочисленный массив:" << endl;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
    }
    cout << "Введите вещественный массив:" << endl;
    for (int i = 0; i < n; ++i)
    {
        cin >> b[i];
    }
    sort(a, n);
    sort(b, n);
    cout << "Отсортированный целочисленный массив:" << endl;
    show(a, n);
    cout << "Отсортированный вещественный массив:" << endl;
    show(b, n);
 
    return 0;
}