#include <iostream>
#include <clocale>
using namespace std;

int main() 
{
    setlocale(LC_ALL,".UTF-8");
    int n;
    cout << "Введите размер матрицы n: ";
    cin >>n;

    int a[n][n];

    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            if (j > i && i + j < n - 1) {a[i][j] = 0;} 
                else {a[i][j] = 1;}
        }
    }
    
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            cout << a[i][j] << '\t';
        }
        cout << endl;
    }

    return 0;
}