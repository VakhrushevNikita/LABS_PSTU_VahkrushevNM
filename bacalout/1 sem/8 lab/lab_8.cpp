

#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

struct Human
{
    char surname[30];
    char name[30];
    char patronymic[30];
    int birthYear;
    int height;
    int weight;
};

void addHumans()
{
    FILE* file = fopen("humans.dat", "wb");
    if (file == nullptr)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }

    Human h;
    int n;

    cout << "Количество людей: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "\nЧеловек " << i + 1 << endl;

        cout << "Фамилия: ";
        cin >> h.surname;

        cout << "Имя: ";
        cin >> h.name;

        cout << "Отчество: ";
        cin >> h.patronymic;

        cout << "Год рождения: ";
        cin >> h.birthYear;

        cout << "Рост: ";
        cin >> h.height;

        cout << "Вес: ";
        cin >> h.weight;

        fwrite(&h, sizeof(Human), 1, file);
    }

    fclose(file);
}

void printHumans()
{
    FILE* file = fopen("humans.dat", "rb");
    if (file == nullptr)
    {
        cout << "Файл не найден\n";
        return;
    }

    Human h;
    int i = 1;

    while (fread(&h, sizeof(Human), 1, file) == 1)
    {
        cout << "\nЧеловек " << i++ << endl;
        cout << "ФИО: " << h.surname << " "
             << h.name << " " << h.patronymic << endl;
        cout << "Год рождения: " << h.birthYear << endl;
        cout << "Рост: " << h.height << endl;
        cout << "Вес: " << h.weight << endl;
    }

    fclose(file);
}

void deleteHumans()
{
    FILE* file = fopen("humans.dat", "rb");
    if (file == nullptr)
    {
        cout << "Файл не найден\n";
        return;
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == nullptr)
    {
        fclose(file);
        cout << "Ошибка создания временного файла\n";
        return;
    }

    Human h;
    int height, weight;
    int deleted = 0;

    cout << "Введите рост для удаления: ";
    cin >> height;

    cout << "Введите вес для удаления: ";
    cin >> weight;

    while (fread(&h, sizeof(Human), 1, file) == 1)
    {
        if (h.height == height && h.weight == weight)
        {
            deleted++;
            continue;
        }

        fwrite(&h, sizeof(Human), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove("humans.dat");
    rename("temp.dat", "humans.dat");

    cout << "Удалено людей: " << deleted << endl;
}

void insertHuman()
{
    FILE* file = fopen("humans.dat", "rb");
    if (file == nullptr)
    {
        cout << "Файл не найден\n";
        return;
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == nullptr)
    {
        fclose(file);
        cout << "Ошибка создания временного файла\n";
        return;
    }

    Human h, newHuman;
    char requiredSurname[30];
    bool found = false;

    cout << "После какой фамилии добавить человека: ";
    cin >> requiredSurname;

    cout << "\nДанные нового человека\n";

    cout << "Фамилия: ";
    cin >> newHuman.surname;

    cout << "Имя: ";
    cin >> newHuman.name;

    cout << "Отчество: ";
    cin >> newHuman.patronymic;

    cout << "Год рождения: ";
    cin >> newHuman.birthYear;

    cout << "Рост: ";
    cin >> newHuman.height;

    cout << "Вес: ";
    cin >> newHuman.weight;

    while (fread(&h, sizeof(Human), 1, file) == 1)
    {
        fwrite(&h, sizeof(Human), 1, temp);

        if (!found && strcmp(h.surname, requiredSurname) == 0)
        {
            fwrite(&newHuman, sizeof(Human), 1, temp);
            found = true;
        }
    }

    fclose(file);
    fclose(temp);

    if (found)
    {
        remove("humans.dat");
        rename("temp.dat", "humans.dat");
        cout << "Человек добавлен\n";
    }
    else
    {
        remove("temp.dat");
        cout << "Фамилия не найдена. Человек не добавлен\n";
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    int choice;

    do
    {
        cout << "\n1. Создать файл и заполнить\n";
        cout << "2. Вывести список людей\n";
        cout << "3. Удалить людей с указанным ростом и весом\n";
        cout << "4. Добавить человека после указанной фамилии\n";
        cout << "0. Выход\n";

        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addHumans();
            break;
        case 2:
            printHumans();
            break;
        case 3:
            deleteHumans();
            break;
        case 4:
            insertHuman();
            break;
        case 0:
            break;
        default:
            cout << "Неверный пункт меню\n";
        }

    } while (choice != 0);

    return 0;
}
