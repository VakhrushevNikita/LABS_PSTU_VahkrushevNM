
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF-8");
    string str1, str2, str3;

    // 1. Ввод и вывод строк
    cout << "Введите первую строку: ";
    getline(cin, str1);
    cout << "Введите вторую строку: ";
    getline(cin, str2);
    cout << "\nПервая строка: " << str1 << endl;
    cout << "Вторая строка: " << str2 << endl;

    // 2. Длина строки
    cout << "\nДлина первой строки: " << str1.length() << endl;
    cout << "Размер второй строки: " << str2.size() << endl;

    // 3. Сложение строк
    str3 = str1 + " " + str2;
    cout << "\nОбъединение строк: " << str3 << endl;

    str3 += "!!!";
    cout << "После добавления текста: " << str3 << endl;

    // 4. Обращение к отдельным символам
    cout << "\nПервый символ: " << str1[0] << endl;
    cout << "Последний символ: " << str1[str1.length() - 1] << endl;

    // 5. Изменение символа
    if (!str1.empty())
    {
        str1[0] = 'A';
        cout << "\nИзмененная первая строка: " << str1 << endl;
    }

    // 6. Получение части строки
    cout << "\nПервые 3 символа: " << str2.substr(0, 3) << endl;

    // 7. Поиск символа и подстроки
    cout << "\nПозиция символа 'a': " << str1.find('a') << endl;
    cout << "Позиция слова: " << str3.find(str2) << endl;

    // 8. Замена части строки
    str3.replace(0, 3, "HELLO");
    cout << "\nПосле замены: " << str3 << endl;

    // 9. Удаление части строки
    str3.erase(0, 2);
    cout << "После удаления двух символов: " << str3 << endl;

    // 10. Вставка текста
    str3.insert(0, "START ");
    cout << "После вставки: " << str3 << endl;

    // 11. Сравнение строк
    if (str1 == str2)
        cout << "\nСтроки одинаковые!" << endl;
    else
        cout << "\nСтроки разные!" << endl;
    if (str1 > str2)
        cout << "Первая строка больше второй по сравнению!" << endl;

    // 12. Проверка пустой строки
    string emptyStr;
    cout << "\nПустая строка? " << emptyStr.empty() << endl;
    emptyStr = "Привет";
    cout << "Теперь пустая строка? " << emptyStr.empty() << endl;

    // 13. Очистка строки
    emptyStr.clear();
    cout << "После очистки: [" << emptyStr << "]" << endl;

    // 14. Добавление отдельных символов
    str1.push_back('!');
    cout << "\nПосле push_back: " << str1 << endl;
    str1.pop_back();
    cout << "После pop_back: " << str1 << endl;

    // 15. Перебор строки циклом
    cout << "\nСимволы первой строки:" << endl;
    for (int i = 0; i < str1.length(); i++)
    {
        cout << "Символ " << i << ": " << str1[i] << endl;
    }

    // 16. Подсчет пробелов
    int spaces = 0;
    for (int i = 0; i < str3.length(); i++)
    {
        if (str3[i] == ' ')
            spaces++;
    }
    cout << "\nКоличество пробелов: " << spaces << endl;

    // 17. Переворот строки
    string reversed = str1;
    for (int i = 0; i < reversed.length() / 2; i++)
    {
        char temp = reversed[i];
        reversed[i] = reversed[reversed.length() - 1 - i];
        reversed[reversed.length() - 1 - i] = temp;
    }
    cout << "\nПеревернутая строка: " << reversed << endl;

    // 18. Преобразование числа в строку
    int number = 12345;
    string numberStr = to_string(number);
    cout << "\nЧисло как строка: " << numberStr << endl;
    cout << "Длина числа-строки: " << numberStr.length() << endl;

    // 19. Преобразование строки в число
    string textNumber = "250";
    int result = stoi(textNumber);

    cout << "\nСтрока как число: " << result << endl;
    cout << "Прибавили 50: " << result + 50 << endl;
    return 0;
}
