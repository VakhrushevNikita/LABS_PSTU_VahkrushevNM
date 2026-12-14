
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
    Stack()
    {
        top = nullptr;
    }
    void Push(int value)// Добавление элемента
    {
        Node* NewNode = new Node(value);
        NewNode->next = top;
        top = NewNode;
    }
    void Pop()// Удаление верхнего элемента
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    void Peek()// Просмотр верхнего элемента
    {
        if (top == nullptr)
        {
            cout << "Стек пуст!" << endl;
            return;
        }
        cout << "Верхний элемент: " << top->data << endl;
    }
    void Show()// Вывод всего стека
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
    void Clear()// Очистка стека
    {
        while (top != nullptr)
        {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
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
    int choice, value;
    do
    {
        cout << "\n1. Добавить элемент";
        cout << "\n2. Удалить верхний элемент";
        cout << "\n3. Посмотреть верхний элемент";
        cout << "\n4. Вывести стек";
        cout << "\n5. Очистить стек";
        cout << "\n0. Выход";
        cout << "\nВаш выбор: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            stack.Push(value);
            break;
        case 2:
            stack.Pop();
            break;
        case 3:
            stack.Peek();
            break;
        case 4:
            stack.Show();
            break;
        case 5:
            stack.Clear();
            cout << "Стек очищен!" << endl;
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
