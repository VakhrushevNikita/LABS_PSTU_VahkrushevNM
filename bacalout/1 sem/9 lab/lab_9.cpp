
#include <iostream>
#include <clocale>
#include <fstream>
#include <string>
using namespace std;

void createFile()
{
    ofstream input("F1.txt");

    if (!input.is_open())
    {
        cout << "Ошибка создания файла\n";
        return;
    }
    string l;
    int n;
    cout << "Введите количество строк в файле (не менее 10): ";
    cin >> n;
    while (n < 10)
    {
        cout << "Введите не менее 10 строк: ";
        cin >> n;
    }
    cin.ignore();
    for (int i = 0; i < n; ++i)
    {
        cout << "Введите строку номер " << i + 1 << ": ";
        getline(cin, l);

        input << l << '\n';
    }
    input.close();
    cout << "Файл F1.txt создан\n";
}

void copyLines()
{
    ifstream input("F1.txt");
    if (!input.is_open())
    {
        cout << "Ошибка открытия F1.txt\n";
        return;
    }
    ofstream output("F2.txt");
    if (!output.is_open())
    {
        cout << "Ошибка создания F2.txt\n";
        input.close();
        return;
    }
    int k;
    cout << "Введите номер строки K: ";
    cin >> k;
    string l;
    int number = 1;
    while (getline(input, l))
    {
        if (number >= k && number <= k + 5)
            output << l << '\n';

        number++;
    }
    input.close();
    output.close();
    cout << "Строки скопированы в F2.txt\n";
}

int countVowelsInLine(string l)
{
    const string vowels[] =
    {
        "а", "е", "ё", "и", "о",
        "у", "ы", "э", "ю", "я",
        "А", "Е", "Ё", "И", "О",
        "У", "Ы", "Э", "Ю", "Я"
    };
    int count = 0;
    for (int i = 0; i < l.length(); )
    {
        unsigned char c = l[i];
        bool found = false;

        if (c >= 128)
        {
            for (int j = 0; j < 20; j++)
            {
                if (l.compare(i, 2, vowels[j]) == 0)
                {
                    count++;
                    found = true;
                    break;
                }
            }
            i += 2;
        }
        else
        {
            if (c == 'a' || c == 'e' || c == 'i' ||
                c == 'o' || c == 'u' ||
                c == 'A' || c == 'E' || c == 'I' ||
                c == 'O' || c == 'U')
            {
                count++;
            }
            i++;
        }
    }
    return count;
}
void countVowels()
{
    ifstream input("F2.txt");
    if (!input.is_open())
    {
        cout << "Ошибка открытия F2.txt\n";
        return;
    }
    string l;
    int total = 0;
    while (getline(input, l))
    {
        total += countVowelsInLine(l);
    }
    input.close();
    cout << "Количество гласных букв в F2: "
         << total << endl;
}
int main()
{
    setlocale(LC_ALL, ".UTF-8");
    int choice;
    do
    {
        cout << "\n1. Создать файл F1\n";
        cout << "2. Скопировать строки из F1 в F2\n";
        cout << "3. Подсчитать гласные в F2\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            createFile();
            break;
        case 2:
            copyLines();
            break;
        case 3:
            countVowels();
            break;
        case 0:
            break;
        default:
            cout << "Неверный пункт меню\n";
        }
    } while (choice != 0);
    return 0;
}
