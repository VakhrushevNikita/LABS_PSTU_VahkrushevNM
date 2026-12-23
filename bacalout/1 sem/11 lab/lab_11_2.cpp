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
    Node* tail;
    int size;
    List()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    void PushFront(int value)
    {
        Node* NewNode = new Node(value);
        NewNode->next = head;
        if (head != nullptr)
            head->prev = NewNode;
        else
            tail = NewNode;

        head = NewNode;
        size++;
    }

    void PushBack(int value)
    {
        Node* NewNode = new Node(value);
        NewNode->prev = tail;
        if (tail != nullptr)
            tail->next = NewNode;
        else
            head = NewNode;

        tail = NewNode;
        size++;
    }

    void InsertAt(int index, int value)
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
        for (int i = 0; i < index; i++)
            current = current->next;

        Node* NewNode = new Node(value);
        NewNode->next = current;
        NewNode->prev = current->prev;
        current->prev->next = NewNode;
        current->prev = NewNode;
        size++;
    }

    void InsertBefore(int element, int value)
    {
        Node* current = head;
        while (current != nullptr && current->data != element)
            current = current->next;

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

    void InsertAfter(int element, int value)
    {
        Node* current = head;
        while (current != nullptr && current->data != element)
            current = current->next;

        if (current == nullptr)
        {
            cout << "Элемент не найден!" << endl;
            return;
        }
        if (current == tail)
        {
            PushBack(value);
            return;
        }
        Node* NewNode = new Node(value);
        NewNode->prev = current;
        NewNode->next = current->next;
        current->next->prev = NewNode;
        current->next = NewNode;
        size++;
    }

    void DeleteMany(int index, int count)
    {
        if (index < 0 || index > size || count < 0)
        {
            cout << "Неверные данные!" << endl;
            return;
        }
        for (int i = 0; i < count && index < size; i++)
        {
            Node* current = head;
            for (int j = 0; j < index; j++)
                current = current->next;

            if (current->prev != nullptr)
                current->prev->next = current->next;
            else
                head = current->next;

            if (current->next != nullptr)
                current->next->prev = current->prev;
            else
                tail = current->prev;

            delete current;
            size--;
        }
    }

    void InsertMany(int index, int count)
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

    void Show()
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



    void SortInsertion(bool ascending)
    {
        if (head == nullptr || head->next == nullptr)
        {
            cout << "Недостаточно элементов!" << endl;
            return;
        }
        Node* current = head->next;
        int step = 1;
        while (current != nullptr)
        {
            int value = current->data;
            Node* prev = current->prev;
            while (prev != nullptr &&
                   (ascending ? prev->data > value : prev->data < value))
            {
                prev->next->data = prev->data;
                prev = prev->prev;
            }
            if (prev == nullptr)
                head->data = value;
            else
                prev->next->data = value;

            cout << "Шаг " << step << ": ";
            Show();
            current = current->next;
            step++;
        }
    }

    

    void Clear()
    {
        while (head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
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
    int n, value, index, element, count, direction;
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

    cout << "\nДобавление в начало." << endl;
    cout << "Введите значение: ";
    cin >> value;
    list.PushFront(value);
    list.Show();

    cout << "\nДобавление в конец." << endl;
    cout << "Введите значение: ";
    cin >> value;
    list.PushBack(value);
    list.Show();

    cout << "\nДобавление по индексу." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Введите значение: ";
    cin >> value;
    list.InsertAt(index, value);
    list.Show();

    cout << "\nДобавление перед элементом." << endl;
    cout << "Перед каким элементом добавить? ";
    cin >> element;
    cout << "Введите значение: ";
    cin >> value;
    list.InsertBefore(element, value);
    list.Show();

    cout << "\nДобавление после элемента." << endl;
    cout << "После какого элемента добавить? ";
    cin >> element;
    cout << "Введите значение: ";
    cin >> value;
    list.InsertAfter(element, value);
    list.Show();

    cout << "\nУдаление K элементов." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько удалить? ";
    cin >> count;
    list.DeleteMany(index, count);
    list.Show();

    cout << "\nДобавление K элементов." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько добавить? ";
    cin >> count;
    list.InsertMany(index, count);
    list.Show();

    cout << "\nСортировка вставками." << endl;
    cout << "1 - по возрастанию, 2 - по убыванию: ";
    cin >> direction;

    if (direction == 1)
        list.SortInsertion(true);
    else if (direction == 2)
        list.SortInsertion(false);
    else
        cout << "Неверный вариант!" << endl;


    return 0;
}

