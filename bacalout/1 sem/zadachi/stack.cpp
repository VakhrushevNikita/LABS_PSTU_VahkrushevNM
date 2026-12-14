
#include <iostream>
using namespace std;
struct Node
{
    char data;
    Node* next_ptr;
};
struct Stack
{
    Node* head;
    int size;
};
void Push(Stack* stack, char value)
{
    Node* new_node = new Node;

    new_node->data = value;
    new_node->next_ptr = stack->head;

    stack->head = new_node;
    stack->size++;
}
char Pop(Stack* stack)
{
    Node* temp = stack->head;
    char value = temp->data;
    stack->head = temp->next_ptr;
    delete temp;
    stack->size--;
    return value;
}
int main()
{
    setlocale(LC_ALL, ".UTF-8");
    Stack stack;
    stack.head = nullptr;
    stack.size = 0;
    char str[1000];
    cout << "Введите строку: ";
    cin.getline(str, 1000);
    bool correct = true;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '(' || str[i] == '[' || str[i] == '{')
        {
            Push(&stack, str[i]);
        }
        else if (str[i] == ')' || str[i] == ']' || str[i] == '}')
        {
            if (stack.head == nullptr)
            {
                correct = false;
                break;
            }
            char last = Pop(&stack);
            if ((str[i] == ')' && last != '(') ||
                (str[i] == ']' && last != '[') ||
                (str[i] == '}' && last != '{'))
            {
                correct = false;
                break;
            }
        }
    }
    if (stack.head != nullptr)
    {
        correct = false;
    }
    if (correct)
        cout << "Скобки расставлены верно";
    else
        cout << "Скобки расставлены неверно";

    return 0;
}
