
#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

struct Student
{
    char surname[30];
    char name[30];
    char patronymic[30];
    char date[11];
    char address[100];
    double rating;
};

void addStudents()
{

    FILE* file = fopen("students.dat", "wb");
    if (file == nullptr)
    {
        cout << "Ошибка открытия файла\n";
        return;
    }

    Student s;
    int n;
    cout << "Количество студентов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "\nСтудент " << i + 1 << endl;
        cout << "Фамилия: ";
        cin >> s.surname;
        cout << "Имя: ";
        cin >> s.name;
        cout << "Отчество: ";
        cin >> s.patronymic;
        cout << "Дата рождения (YYYY-MM-DD): ";
        cin >> s.date;
        cin.ignore();
        cout << "Адрес: ";
        cin.getline(s.address, 100);
        cout << "Рейтинг: ";
        cin >> s.rating;

        fwrite(&s, sizeof(Student), 1, file);
    }

    fclose(file);
}

void printStudents()
{
    FILE* file = fopen("students.dat", "rb");
    if (file == nullptr)
    {
        cout << "Файл не найден\n";
        return;
    }

    Student s;
    while (fread(&s, sizeof(Student), 1, file) == 1)
    {
        cout << "\n" << s.surname << " " << s.name << " "
             << s.patronymic << "\n";
        cout << "Дата рождения: " << s.date << endl;
        cout << "Адрес: " << s.address << endl;
        cout << "Рейтинг: " << s.rating << endl;
    }

    fclose(file);
}

void deleteDuplicates()
{
    FILE* file = fopen("students.dat", "rb");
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

    Student s, other;
    bool duplicate;

    while (fread(&s, sizeof(Student), 1, file) == 1)
    {
        duplicate = false;

        FILE* check = fopen("temp.dat", "rb");
        if (check == nullptr)
        {
            cout << "Ошибка открытия временного файла\n";
            fclose(file);
            fclose(temp);
            return;
        }

        while (fread(&other, sizeof(Student), 1, check) == 1)
        {
            if (strcmp(s.date, other.date) == 0)
            {
                duplicate = true;
                break;
            }
        }

        fclose(check);

        if (!duplicate)
            fwrite(&s, sizeof(Student), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    cout << "Удаление совпадающих дат завершено\n";
}

void insertStudent()
{
    FILE* file = fopen("students.dat", "rb");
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

    Student s, newStudent;
    char requiredSurname[30];
    bool found = false;

    cout << "Перед какой фамилией добавить студента: ";
    cin >> requiredSurname;

    cout << "\nДанные нового студента\n";
    cout << "Фамилия: ";
    cin >> newStudent.surname;
    cout << "Имя: ";
    cin >> newStudent.name;
    cout << "Отчество: ";
    cin >> newStudent.patronymic;
    cout << "Дата рождения (YYYY-MM-DD): ";
    cin >> newStudent.date;
    cin.ignore();
    cout << "Адрес: ";
    cin.getline(newStudent.address, 100);
    cout << "Рейтинг: ";
    cin >> newStudent.rating;

    while (fread(&s, sizeof(Student), 1, file) == 1)
    {
        if (!found && strcmp(s.surname, requiredSurname) == 0)
        {
            fwrite(&newStudent, sizeof(Student), 1, temp);
            found = true;
        }

        fwrite(&s, sizeof(Student), 1, temp);
    }

    fclose(file);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "Студент добавлен\n";
    else
        cout << "Фамилия не найдена. Новый студент не добавлен\n";
}

int main()
{
    setlocale(LC_ALL,".UTF-8");
    int choice;

    do
    {
        cout << "\n1. Создать файл и заполнить\n";
        cout << "2. Вывести студентов\n";
        cout << "3. Удалить совпадающие даты рождения\n";
        cout << "4. Добавить перед указанной фамилией\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudents();
            break;
        case 2:
            printStudents();
            break;
        case 3:
            deleteDuplicates();
            break;
        case 4:
            insertStudent();
            break;
        case 0:
            break;
        default:
            cout << "Неверный пункт меню\n";
        }

    } while (choice != 0);

    return 0;
}
