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
struct Stack
{
    Node* top;
    int size;
    Stack()
    {
        top = nullptr;
        size = 0;
    }

    void Push(int value)
    {
        Node* NewNode = new Node(value);
        NewNode->next = top;
        top = NewNode;
        size++;
    }

        void PushBack(int value)
    {
        Node* NewNode = new Node(value);
        if (top == nullptr)
        {
            top = NewNode;
        }
        else
        {
            Node* current = top;
            while (current->next != nullptr)
                current = current->next;
            current->next = NewNode;
        }
        size++;
    }

    void InsertAt(int index, int value)
    {
        if (index < 0 || index > size)
        {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        if (index == 0)
        {
            Push(value);
            return;
        }
        Node* current = top;
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        current->next = NewNode;
        size++;
    }

    void InsertBefore(int target, int value)
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        if (top->data == target)
        {
            Push(value);
            return;
        }
        Node* current = top;
        while (current->next != nullptr && current->next->data != target)
            current = current->next;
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

    void InsertAfter(int target, int value)
    {
        Node* current = top;
        while (current != nullptr && current->data != target)
            current = current->next;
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

    void DeleteAt(int index)
    {
        if (index < 0 || index >= size)
        {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        if (index == 0)
        {
            Pop();
            return;
        }
        Node* current = top;
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        size--;
    }

    void DeleteMany(int index, int count)
    {
        if (index < 0 || index >= size || count <= 0)
        {
            cout << "Некорректные параметры удаления!" << endl;
            return;
        }
        for (int i = 0; i < count && index < size; i++)
            DeleteAt(index);
    }

    void InsertMany(int index, int count)
    {
        if (index < 0 || index > size || count <= 0)
        {
            cout << "Некорректные параметры вставки!" << endl;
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

    void Pop()
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        delete temp;
        size--;
    }

    void PushMany(int count)
    {
        if (count < 0)
        {
            cout << "Неверное количество!" << endl;
            return;
        }
        int value;
        for (int i = 0; i < count; i++)
        {
            cout << "Введите элемент: ";
            cin >> value;
            Push(value);
        }
    }

    void PopMany(int count)
    {
        if (count < 0)
        {
            cout << "Неверное количество!" << endl;
            return;
        }
        for (int i = 0; i < count && top != nullptr; i++)
            Pop();
    }

    void Peek()
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        cout << "Верхний элемент: " << top->data << endl;
    }

    void Show()
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        Node* current = top;
        while (current != nullptr)
        {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void SortInsertion(bool ascending)
    {
        if (size < 2)
        {
            cout << "Недостаточно элементов!" << endl;
            return;
        }

        int* arr = new int[size];
        Node* current = top;

        for (int i = 0; i < size; i++)
        {
            arr[i] = current->data;
            current = current->next;
        }

        for (int i = 1; i < size; i++)
        {
            int value = arr[i];
            int j = i - 1;

            while (j >= 0 &&
                (ascending ? arr[j] > value : arr[j] < value))
            {
                arr[j + 1] = arr[j];
                j--;
            }

            arr[j + 1] = value;

            cout << "Шаг " << i << ": ";

            for (int k = 0; k < size; k++)
                cout << arr[k] << " ";

            cout << endl;
        }

        Clear();

        for (int i = size - 1; i >= 0; i--)
            Push(arr[i]);

        delete[] arr;
    }

    void Clear()
    {
        while (top != nullptr)
        {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
        size = 0;
    }

    ~Stack()
    {
        Clear();
    }
};

int main()
{
    setlocale(LC_ALL, ".UTF-8");
    Stack stack;
    int n, value, count, direction, index, target;
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    if (n < 0)
        n = 0;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент №" << i + 1 << ": ";
        cin >> value;
        stack.Push(value);
    }

    cout << "\nНачальный стек (сверху вниз): ";
    stack.Show();

    cout << "\nДобавление одного элемента." << endl;
    cout << "Введите значение: ";
    cin >> value;
    stack.Push(value);
    stack.Show();

    cout << "\nДобавление K элементов." << endl;
    cout << "Сколько добавить? ";
    cin >> count;
    stack.PushMany(count);
    stack.Show();

    cout << "\nПросмотр верхнего элемента." << endl;
    stack.Peek();

    cout << "\nУдаление верхнего элемента." << endl;
    stack.Pop();
    stack.Show();

    cout << "\nУдаление K элементов." << endl;
    cout << "Сколько удалить? ";
    cin >> count;
    stack.PopMany(count);
    stack.Show();

    cout << "\nДобавление элемента в конец стека." << endl;
    cout << "Введите значение: ";
    cin >> value;
    stack.PushBack(value);
    stack.Show();

    cout << "\nДобавление элемента по индексу." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Введите значение: ";
    cin >> value;
    stack.InsertAt(index, value);
    stack.Show();

    cout << "\nВставка элемента перед заданным значением." << endl;
    cout << "Введите искомое значение: ";
    cin >> target;
    cout << "Введите новое значение: ";
    cin >> value;
    stack.InsertBefore(target, value);
    stack.Show();

    cout << "\nВставка элемента после заданного значения." << endl;
    cout << "Введите искомое значение: ";
    cin >> target;
    cout << "Введите новое значение: ";
    cin >> value;
    stack.InsertAfter(target, value);
    stack.Show();

    cout << "\nУдаление K элементов с заданного индекса." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> count;
    stack.DeleteMany(index, count);
    stack.Show();

    cout << "\nДобавление K элементов с заданного индекса." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> count;
    stack.InsertMany(index, count);
    stack.Show();

    cout << "\nСортировка методом вставки." << endl;
    cout << "1 - по возрастанию, 2 - по убыванию: ";
    cin >> direction;

    if (direction == 1)
        stack.SortInsertion(true);
    else if (direction == 2)
        stack.SortInsertion(false);
    else
        cout << "Неверный вариант!" << endl;
    cout << "\nИтоговый стек (сверху вниз): ";
    stack.Show();

    return 0;
}
