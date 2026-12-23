#include <iostream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

struct List
{
    Node* head;
    int size;
    List()
    {
        head = nullptr;
        size = 0;
    }

    void PushFront(int value) // Добавление в начало
    {
        Node* NewNode = new Node(value);
        NewNode->next = head;
        head = NewNode;
        size++;
    }

    void PushBack(int value) // Добавление в конец
    {
        Node* NewNode = new Node(value);
        if (head == nullptr)
        {
            head = NewNode;
            size++;
            return;
        }
        Node* current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = NewNode;
        size++;
    }

    void InsertAt(int index, int value) // Добавление по индексу
    {
        if (index < 0 || index > size)
        {
            cout << "Неверный индекс!" << endl;
            return;
        }
        if (index == 0)
        {
            PushFront(value);
            return;
        }
        Node* current = head;
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        current->next = NewNode;
        size++;
    }

    void InsertBefore(int element, int value) // Добавление перед элементом
    {
        if (head == nullptr)
        {
            cout << "Список пуст!" << endl;
            return;
        }
        if (head->data == element)
        {
            PushFront(value);
            return;
        }
        Node* current = head;
        while (current->next != nullptr && current->next->data != element)
        {
            current = current->next;
        }
        if (current->next == nullptr)
        {
            cout << "Элемент не найден!" << endl;
            return;
        }
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        current->next = NewNode;
        size++;
    }

    void InsertAfter(int element, int value) // Добавление после элемента
    {
        Node* current = head;
        while (current != nullptr && current->data != element)
        {
            current = current->next;
        }
        if (current == nullptr)
        {
            cout << "Элемент не найден!" << endl;
            return;
        }
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        current->next = NewNode;
        size++;
    }

    void DeleteMany(int index, int count) // Удаление K элементов
    {
        if (index < 0 || index >= size || count < 0)
        {
            cout << "Неверные данные!" << endl;
            return;
        }
        for (int i = 0; i < count && index < size; i++)
        {
            Node* temp;
            if (index == 0)
            {
                temp = head;
                head = head->next;
            }
            else
            {
                Node* current = head;

                for (int j = 0; j < index - 1; j++)
                {
                    current = current->next;
                }

                temp = current->next;
                current->next = temp->next;
            }
            delete temp;
            size--;
        }
    }

    void InsertMany(int index, int count) // Добавление K элементов
    {
        if (index < 0 || index > size || count < 0)
        {
            cout << "Неверные данные!" << endl;
            return;
        }
        int value;
        for (int i = 0; i < count; i++)
        {
            cout << "Введите элемент: ";
            cin >> value;

            InsertAt(index + i, value);
        }
    }

    void Show() // Вывод списка
    {
        if (head == nullptr)
        {
            cout << "Список пуст!" << endl;
            return;
        }
        Node* current = head;
        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void Sort(bool ascending) // Сортировка методом вставки
    {
        if (head == nullptr || head->next == nullptr)
        {
            cout << "Недостаточно элементов для сортировки." << endl;
            return;
        }
        Node* sortedEnd = head;
        int step = 1;
        while (sortedEnd->next != nullptr)
        {
            Node* current = sortedEnd->next;
            int value = current->data;
            Node* prev = nullptr;
            Node* pos = head;
            while (pos != current && (ascending ? pos->data <= value : pos->data >= value))
            {
                prev = pos;
                pos = pos->next;
            }
            if (pos == current)
            {
                sortedEnd = current;
            }
            else
            {
                sortedEnd->next = current->next;

                if (prev == nullptr)
                {
                    current->next = head;
                    head = current;
                }
                else
                {
                    current->next = pos;
                    prev->next = current;
                }
            }
            cout << "Шаг " << step << ": ";
            Show();
            step++;
        }
    }

    void Clear() // Очистка памяти
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        size = 0;
    }

    ~List()
    {
        Clear();
    }
};

int main()
{
    setlocale(LC_ALL, ".UTF-8");
    List list;
    int n, value;
    int index, element, count;
    // 1. Создание начального списка
    cout << "Введите количество начальных элементов: ";
    cin >> n;

    if (n < 0)
        n = 0;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент №" << i + 1 << ": ";
        cin >> value;
        list.PushBack(value);
    }

    cout << "\nНачальный список: ";
    list.Show();

    // 2. Добавление в начало
    cout << "\nДобавление элемента в начало." << endl;
    cout << "Введите значение: ";
    cin >> value;

    list.PushFront(value);
    list.Show();

    // 3. Добавление в конец
    cout << "\nДобавление элемента в конец." << endl;
    cout << "Введите значение: ";
    cin >> value;

    list.PushBack(value);
    list.Show();

    // 4. Добавление по индексу
    cout << "\nДобавление элемента по индексу." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Введите значение: ";
    cin >> value;

    list.InsertAt(index, value);
    list.Show();

    // 5. Добавление перед заданным элементом
    cout << "\nДобавление перед заданным элементом." << endl;
    cout << "Перед каким элементом добавить? ";
    cin >> element;
    cout << "Введите новое значение: ";
    cin >> value;

    list.InsertBefore(element, value);
    list.Show();

    // 6. Добавление после заданного элемента
    cout << "\nДобавление после заданного элемента." << endl;
    cout << "После какого элемента добавить? ";
    cin >> element;
    cout << "Введите новое значение: ";
    cin >> value;

    list.InsertAfter(element, value);
    list.Show();

    // 7. Удаление K элементов
    cout << "\nУдаление K элементов с заданного индекса." << endl;
    cout << "Введите начальный индекс: ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> count;

    list.DeleteMany(index, count);
    list.Show();

    // 8. Добавление K элементов
    cout << "\nДобавление K элементов с заданного индекса." << endl;
    cout << "Введите начальный индекс: ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> count;

    list.InsertMany(index, count);
    list.Show();

    // 9. Сортировка методом вставки
    cout << "\nСортировка списка методом вставки." << endl;
    cout << "1 - по возрастанию, 2 - по убыванию: ";

    int direction;
    cin >> direction;

    if (direction == 1)
        list.Sort(true);
    else if (direction == 2)
        list.Sort(false);
    else
        cout << "Неверный вариант сортировки!" << endl;

    cout << "\nИтоговый список: ";
    list.Show();

    return 0;
}
