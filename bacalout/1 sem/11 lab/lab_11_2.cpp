
#include <iostream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node* prev;
    Node(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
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
        if (head != nullptr)
        {
            head->prev = NewNode;
        }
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
        NewNode->prev = current;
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
        if (index == size)
        {
            PushBack(value);
            return;
        }
        Node* current = head;
        for (int i = 0; i < index - 1; i++)
        {
            current = current->next;
        }
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        NewNode->prev = current;
        current->next->prev = NewNode;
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
        NewNode->prev = current;
        if (current->next != nullptr)
        {
            current->next->prev = NewNode;
        }
        current->next = NewNode;
        size++;
    }
    void InsertBefore(int element, int value)// Добавление перед элементом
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
        if (current == head)
        {
            PushFront(value);
            return;
        }
        Node* NewNode = new Node(value);
        NewNode->next = current;
        NewNode->prev = current->prev;
        current->prev->next = NewNode;
        current->prev = NewNode;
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
        Node* current = head;
        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }
        if (current->prev != nullptr)
        {
            current->prev->next = current->next;
        }
        else
        {
            head = current->next;
        }
        if (current->next != nullptr)
        {
            current->next->prev = current->prev;
        }
        delete current;
        size--;
    }
    void DeleteMany(int index, int count)// Удаление X элементов начиная с индекса
    {
        if (count < 0 || index < 0 || index > size)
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
        Node* sortedHead = nullptr;
        Node* current = head;
        while (current != nullptr)
        {
            Node* nextNode = current->next;
            current->next = nullptr;
            current->prev = nullptr;
            if (sortedHead == nullptr ||
                (ascending ? current->data < sortedHead->data :
                             current->data > sortedHead->data))
            {
                current->next = sortedHead;
                if (sortedHead != nullptr)
                {
                    sortedHead->prev = current;
                }
                sortedHead = current;
            }
            else
            {
                Node* pos = sortedHead;
                while (pos->next != nullptr &&
                       (ascending ? pos->next->data <= current->data :
                                    pos->next->data >= current->data))
                {
                    pos = pos->next;
                }
                current->next = pos->next;
                current->prev = pos;
                if (pos->next != nullptr)
                {
                    pos->next->prev = current;
                }
                pos->next = current;
            }
            current = nextNode;
        }
        head = sortedHead;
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
    void ShowReverse()// Вывод списка в обратном порядке
    {
        if (head == nullptr)
        {
            cout << "Список пуст!" << endl;
            return;
        }
        Node* current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->prev;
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
        cout << "13. Показать список в обратном порядке" << endl;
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
        case 13:
            list.ShowReverse();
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
