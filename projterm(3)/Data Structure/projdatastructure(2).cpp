// mashin hesab tabdil ebarat riazi
#include <iostream>
using namespace std;

char stack[100];
int head = -1;
string stack2[100];
int head2 = -1;

void push(char x)
{
    head++;
    stack[head] = x;
}
char pop()
{
    char x = stack[head];
    head--;
    return x;
}
int priority(char x)
{
    if (x == '*' || x == '/')
        return 2;
    if (x == '+' || x == '-')
        return 1;
    return 0;
}
bool isoperator(char x)
{
    if (x == '+' || x == '-' || x == '*' || x == '/')
        return true;
    return false;
}

void intopost(char exp[])
{
    head = -1;
    for (int i = 0; exp[i] != '\0'; i++)
    {
        if ((exp[i] >= 'A' && exp[i] <= 'Z') ||
            (exp[i] >= 'a' && exp[i] <= 'z') ||
            (exp[i] >= '0' && exp[i] <= '9'))
        {
            cout << exp[i];
        }
        else if (exp[i] == '(')
        {
            push(exp[i]);
        }
        else if (exp[i] == ')')
        {
            while (head != -1 && stack[head] != '(')
            {
                cout << pop();
            }
            if (head != -1)
                pop();
        }
        else if (isoperator(exp[i]))
        {
            while (head != -1 && stack[head] != '(' && priority(stack[head]) >= priority(exp[i]))
            {
                cout << pop();
            }
            push(exp[i]);
        }
    }
    while (head != -1)
    {
        cout << pop();
    }
}

void intopre(char exp[])
{
    char rev[100];
    int j = 0;
    head = -1;

    for (int i = 0; exp[i] != '\0'; i++)
    {
        rev[j] = exp[i];

        if (rev[j] == '(')
            rev[j] = ')';

        else if (rev[j] == ')')
            rev[j] = '(';

        j++;
    }

    rev[j] = '\0';

    for (int i = 0; i < j / 2; i++)
    {
        char temp = rev[i];
        rev[i] = rev[j - 1 - i];
        rev[j - 1 - i] = temp;
    }

    char result[100];
    int k = 0;

    for (int i = 0; rev[i] != '\0'; i++)
    {
        if ((rev[i] >= 'A' && rev[i] <= 'Z') ||
            (rev[i] >= 'a' && rev[i] <= 'z') ||
            (rev[i] >= '0' && rev[i] <= '9'))
        {
            result[k++] = rev[i];
        }

        else if (rev[i] == '(')
        {
            push(rev[i]);
        }

        else if (rev[i] == ')')
        {
            while (head != -1 && stack[head] != '(')
            {
                result[k++] = pop();
            }

            if (head != -1)
                pop();
        }

        else if (isoperator(rev[i]))
        {
            while (head != -1 && stack[head] != '(' &&
                   priority(stack[head]) > priority(rev[i]))
            {
                result[k++] = pop();
            }
            push(rev[i]);
        }
    }

    while (head != -1)
    {
        result[k++] = pop();
    }

    result[k] = '\0';

    for (int i = k - 1; i >= 0; i--)
    {
        cout << result[i];
    }
}

void push2(string x)
{
    head2++;
    stack2[head2] = x;
}

string pop2()
{
    string x = stack2[head2];
    head2--;
    return x;
}

void posttoin(char exp[])
{
    head2 = -1;

    for (int i = 0; exp[i] != '\0'; i++)
    {
        if (exp[i] == ' ')
            continue;

        if (!isoperator(exp[i]))
        {
            string temp = "";
            temp += exp[i];
            push2(temp);
        }

        else
        {
            string b = pop2();
            string a = pop2();

            string temp = "(" + a + exp[i] + b + ")";

            push2(temp);
        }
    }

    cout << pop2();
}

void pretoin(char exp[])
{
    head2 = -1;
    int length = 0;

    for (int i = 0; exp[i] != '\0'; i++)
        length++;

    for (int i = length - 1; i >= 0; i--)
    {
        if (exp[i] == ' ')
            continue;

        if (!isoperator(exp[i]))
        {
            string temp = "";
            temp += exp[i];
            push2(temp);
        }

        else
        {
            string a = pop2();
            string b = pop2();

            string temp = "(" + a + exp[i] + b + ")";

            push2(temp);
        }
    }

    cout << pop2();
}

int main()
{
    char exp[100];
    int choice;

    cout << "Enter expression: ";
    cin.getline(exp, 100);

    cout << "\n1. Infix to Postfix";
    cout << "\n2. Infix to Prefix";
    cout << "\n3. Postfix to Infix";
    cout << "\n4. Prefix to Infix";

    cout << "\nEnter your choice: ";
    cin >> choice;

    cout << "\nResult: ";

    if (choice == 1)
        intopost(exp);
    else if (choice == 2)
        intopre(exp);

    else if (choice == 3)
        posttoin(exp);

    else if (choice == 4)
        pretoin(exp);

    else
        cout << "Invalid choice!";

    return 0;
}