#include <iostream>
#include <clocale>
using namespace std;

int main() 
{
    setlocale(LC_ALL,".UTF-8");
    int n;
    cout << "Введите размер матрицы n: ";
    cin >> n;

    int a[n][n];

    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            a[i][j] = 0;
        }
    }

    int r  = (n - 1) / 2;

    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {

            int di = i - r;
            int dj = j - r;
            if (di < 0) di = -di;
            if (dj < 0) dj = -dj;

            if (di + dj == r) 
            {
                a[i][j] = 1;
            }
        }
    }

    cout << "\nРезультат:\n";
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}