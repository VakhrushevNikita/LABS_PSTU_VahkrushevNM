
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
    Queue()
    {
        front = nullptr;
        rear = nullptr;
    }
    void PushBack(int value)// Добавление элемента в конец
    {
        Node* NewNode = new Node(value);
        if (front == nullptr)
        {
            front = NewNode;
            rear = NewNode;
            return;
        }
        rear->next = NewNode;
        rear = NewNode;
    }
    void PopFront()// Удаление элемента из начала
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
    }
    void Front()// Просмотр первого элемента
    {
        if (front == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Первый элемент: " << front->data << endl;
    }
    void Back()// Просмотр последнего элемента
    {
        if (rear == nullptr)
        {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Последний элемент: " << rear->data << endl;
    }
    void Show()// Вывод всей очереди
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
    void Clear()// Очистка очереди
    {
        while (front != nullptr)
        {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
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
    int choice, value;
    do
    {
        cout << "\n1. Добавить элемент";
        cout << "\n2. Удалить первый элемент";
        cout << "\n3. Посмотреть первый элемент";
        cout << "\n4. Посмотреть последний элемент";
        cout << "\n5. Вывести очередь";
        cout << "\n6. Очистить очередь";
        cout << "\n0. Выход";
        cout << "\nВаш выбор: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            queue.PushBack(value);
            break;
        case 2:
            queue.PopFront();
            break;
        case 3:
            queue.Front();
            break;
        case 4:
            queue.Back();
            break;
        case 5:
            queue.Show();
            break;
        case 6:
            queue.Clear();
            cout << "Очередь очищена!" << endl;
            break;
        case 0:
            cout << "Выход." << endl;
            break;
        default:
            cout << "Неверный пункт меню!" << endl;
        }
    } while (choice != 0);
    return 0;
}
