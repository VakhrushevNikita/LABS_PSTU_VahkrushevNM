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
struct Queue
{
    Node* front;
    Node* rear;
    int size;
    Queue()
    {
        front = nullptr;
        rear = nullptr;
        size = 0;
    }

    void Enqueue(int value)
    {
        Node* NewNode = new Node(value);
        if (front == nullptr)
        {
            front = NewNode;
            rear = NewNode;
        }
        else
        {
            rear->next = NewNode;
            rear = NewNode;
        }
        size++;
    }

    void Dequeue()
    {
        if (front == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr)
            rear = nullptr;

        delete temp;
        size--;
    }

        void EnqueueFront(int value)
    {
        Node* NewNode = new Node(value);
        NewNode->next = front;
        front = NewNode;
        if (rear == nullptr)
            rear = NewNode;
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
            EnqueueFront(value);
            return;
        }
        if (index == size)
        {
            Enqueue(value);
            return;
        }
        Node* current = front;
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        Node* NewNode = new Node(value);
        NewNode->next = current->next;
        current->next = NewNode;
        size++;
    }

    void InsertBefore(int target, int value)
    {
        if (front == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        if (front->data == target)
        {
            EnqueueFront(value);
            return;
        }
        Node* current = front;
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
        Node* current = front;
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
        if (current == rear)
            rear = NewNode;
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
            Dequeue();
            return;
        }
        Node* current = front;
        for (int i = 0; i < index - 1; i++)
            current = current->next;
        Node* temp = current->next;
        current->next = temp->next;
        if (temp == rear)
            rear = current;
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

    void EnqueueMany(int count)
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
            Enqueue(value);
        }
    }

    void DequeueMany(int count)
    {
        if (count < 0)
        {
            cout << "Неверное количество!" << endl;
            return;
        }
        for (int i = 0; i < count && front != nullptr; i++)
            Dequeue();
    }

    void Front()
    {
        if (front == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Первый элемент: " << front->data << endl;
    }

    void Back()
    {
        if (rear == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Последний элемент: " << rear->data << endl;
    }

    void Show()
    {
        if (front == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        Node* current = front;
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
        Node* current = front;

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

        for (int i = 0; i < size; i++)
            Enqueue(arr[i]);

        delete[] arr;
    }

    void Clear()
    {
        while (front != nullptr)
        {
            Node* temp = front;
            front = front->next;
            delete temp;
        }

        rear = nullptr;
        size = 0;
    }

    ~Queue()
    {
        Clear();
    }
};

int main()
{
    setlocale(LC_ALL, ".UTF-8");
    Queue queue;
    int n, value, count, direction, target, index;
    cout << "Введите количество начальных элементов: ";
    cin >> n;
    if (n < 0)
        n = 0;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент №" << i + 1 << ": ";
        cin >> value;
        queue.Enqueue(value);
    }

    cout << "\nНачальная очередь: ";
    queue.Show();

    cout << "\nДобавление одного элемента." << endl;
    cout << "Введите значение: ";
    cin >> value;
    queue.Enqueue(value);
    queue.Show();

    cout << "\nДобавление K элементов." << endl;
    cout << "Сколько добавить? ";
    cin >> count;
    queue.EnqueueMany(count);
    queue.Show();

    cout << "\nПросмотр первого элемента." << endl;
    queue.Front();

    cout << "\nПросмотр последнего элемента." << endl;
    queue.Back();

    cout << "\nУдаление первого элемента." << endl;
    queue.Dequeue();
    queue.Show();

    cout << "\nУдаление K элементов." << endl;
    cout << "Сколько удалить? ";
    cin >> count;
    queue.DequeueMany(count);
    queue.Show();

    cout << "\nДобавление элемента в начало очереди." << endl;
    cout << "Введите значение: ";
    cin >> value;
    queue.EnqueueFront(value);
    queue.Show();

    cout << "\nДобавление элемента по индексу." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Введите значение: ";
    cin >> value;
    queue.InsertAt(index, value);
    queue.Show();

    cout << "\nВставка элемента перед заданным значением." << endl;
    cout << "Введите искомое значение: ";
    cin >> target;
    cout << "Введите новое значение: ";
    cin >> value;
    queue.InsertBefore(target, value);
    queue.Show();

    cout << "\nВставка элемента после заданного значения." << endl;
    cout << "Введите искомое значение: ";
    cin >> target;
    cout << "Введите новое значение: ";
    cin >> value;
    queue.InsertAfter(target, value);
    queue.Show();

    cout << "\nУдаление K элементов с заданного индекса." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько элементов удалить? ";
    cin >> count;
    queue.DeleteMany(index, count);
    queue.Show();

    cout << "\nДобавление K элементов с заданного индекса." << endl;
    cout << "Введите индекс: ";
    cin >> index;
    cout << "Сколько элементов добавить? ";
    cin >> count;
    queue.InsertMany(index, count);
    queue.Show();

    cout << "\nСортировка методом вставки." << endl;
    cout << "1 - по возрастанию, 2 - по убыванию: ";
    cin >> direction;

    if (direction == 1)
        queue.SortInsertion(true);
    else if (direction == 2)
        queue.SortInsertion(false);
    else
        cout << "Неверный вариант!" << endl;

    cout << "\nИтоговая очередь: ";
    queue.Show();

    return 0;
}
