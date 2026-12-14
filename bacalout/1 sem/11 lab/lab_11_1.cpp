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
    void PushFront(int value)// Добавление в начало
    {
        Node* NewNode = new Node(value);
        NewNode->next = head;
        head = NewNode;
        size++;
    }
    void PushBack(int value)// Добавление в конец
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
    void InsertAt(int index, int value)// Добавление по индексу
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
    void InsertAfter(int element, int value)// Добавление после элемента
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
    void InsertBefore(int element, int value)// Добавление перед элементом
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
        while (current->next != nullptr &&
               current->next->data != element)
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
    void InsertMany(int index, int count)// Добавление X элементов начиная с индекса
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
    void DeleteAt(int index)// Удаление элемента по индексу
    {
        if (index < 0 || index >= size)
        {
            cout << "Неверный индекс!" << endl;
            return;
        }
        Node* temp;
        if (index == 0)
        {
            temp = head;
            head = head->next;
        }
        else
        {
            Node* current = head;

            for (int i = 0; i < index - 1; i++)
            {
                current = current->next;
            }

            temp = current->next;
            current->next = temp->next;
        }
        delete temp;
        size--;
    }
    void DeleteMany(int index, int count) // Удаление X элементов начиная с индекса
    {
        if (index < 0 || index >= size || count < 0)
        {
            cout << "Неверные данные!" << endl;
            return;
        }
        for (int i = 0; i < count && index < size; i++)
        {
            DeleteAt(index);
        }
    }
    void Sort(bool ascending)// Сортировка методом вставки
    {
        if (head == nullptr || head->next == nullptr)
        {
            return;
        }
        Node* sortedEnd = head;
        while (sortedEnd->next != nullptr)
        {
            Node* current = sortedEnd->next;
            int value = current->data;
            Node* prev = nullptr;
            Node* pos = head;
            while (pos != current &&
                   (ascending ? pos->data <= value : pos->data >= value))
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
        }
    }
    void DoubleList()// Удвоение списка
    {
        int count = size;
        Node* current = head;
        for (int i = 0; i < count; i++)
        {
            int value = current->data;
            current = current->next;

            PushBack(value);
        }
    }
    void Show()// Вывод списка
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
    void Clear()// Очистка памяти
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
    int choice;
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент №" << i + 1 << ": ";
        cin >> value;

        list.PushBack(value);
    }
    do
    {
        cout << "\n----- МЕНЮ -----" << endl;
        cout << "1. Добавить в начало" << endl;
        cout << "2. Добавить в конец" << endl;
        cout << "3. Добавить по индексу" << endl;
        cout << "4. Добавить после элемента" << endl;
        cout << "5. Добавить перед элементом" << endl;
        cout << "6. Добавить X элементов с индекса" << endl;
        cout << "7. Удалить элемент по индексу" << endl;
        cout << "8. Удалить X элементов с индекса" << endl;
        cout << "9. Сортировка по возрастанию" << endl;
        cout << "10. Сортировка по убыванию" << endl;
        cout << "11. Удвоить список" << endl;
        cout << "12. Показать список" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        cin >> choice;
        int index, element, count;
        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            list.PushFront(value);
            break;
        case 2:
            cout << "Введите значение: ";
            cin >> value;
            list.PushBack(value);
            break;
        case 3:
            cout << "Введите индекс: ";
            cin >> index;
            cout << "Введите значение: ";
            cin >> value;
            list.InsertAt(index, value);
            break;
        case 4:
            cout << "После какого элемента добавить? ";
            cin >> element;
            cout << "Введите значение: ";
            cin >> value;
            list.InsertAfter(element, value);
            break;
        case 5:
            cout << "Перед каким элементом добавить? ";
            cin >> element;
            cout << "Введите значение: ";
            cin >> value;
            list.InsertBefore(element, value);
            break;
        case 6:
            cout << "Введите начальный индекс: ";
            cin >> index;
            cout << "Сколько элементов добавить? ";
            cin >> count;
            list.InsertMany(index, count);
            break;
        case 7:
            cout << "Введите индекс: ";
            cin >> index;
            list.DeleteAt(index);
            break;
        case 8:
            cout << "Введите начальный индекс: ";
            cin >> index;
            cout << "Сколько элементов удалить? ";
            cin >> count;
            list.DeleteMany(index, count);
            break;
        case 9:
            list.Sort(true);
            cout << "Список отсортирован по возрастанию." << endl;
            break;
        case 10:
            list.Sort(false);
            cout << "Список отсортирован по убыванию." << endl;
            break;
        case 11:
            list.DoubleList();
            cout << "Список удвоен." << endl;
            break;
        case 12:
            list.Show();
            break;
        case 0:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Такой команды нет!" << endl;
        }
        if (choice != 0)
        {
            cout << "Текущий список: ";
            list.Show();
        }
    } while (choice != 0);
    return 0;
}
