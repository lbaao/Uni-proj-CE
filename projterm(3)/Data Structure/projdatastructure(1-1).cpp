// Sakhtar link list halghavi.
#include <iostream>
using namespace std;

class node
{
    friend class list;
    int data;
    node *next;
};

class list
{
    node *last;

public:
    list()
    {
        last = NULL;
    }

    ~list()
    {
        while (last)
            deletefirst();
    }
    void print()
    {
        if (!last)
        {
            cout << "list is empty....";
            return;
        }
        node *p = last->next;
        do
        {
            cout << p->data << "-->";
            p = p->next;
        } while (p != last->next);
    }

    void insertfirst(int x)
    {
        node *p = new node;
        p->data = x;
        if (!last)
        {
            p->next = p;
            last = p;
            return;
        }
        p->next = last->next;
        last->next = p;
    }

    void insertend(int x)
    {
        insertfirst(x);
        last = last->next;
    }

    void deletefirst()
    {
        if (!last)
        {
            cout << "list is empty..";
            return;
        }
        node *p = last->next;
        if (p == last)
        {
            delete p;
            last = NULL;
            return;
        }
        last->next = p->next;
        delete p;
    }
    void deleteend()
    {
        if (!last)
        {
            cout << "list is empty..";
            return;
        }
        if (last->next == last)
        {
            delete last;
            last = NULL;
            return;
        }
        node *q = last->next;
        while (q->next != last)
            q = q->next;
        q->next = last->next;
        delete last;
        last = q;
    }

    int size()
    {
        if (!last)
            return 0;
        int num = 0;
        node *p = last->next;
        do
        {
            num++;
            p = p->next;
        } while (p != last->next);
        return num;
    }

    void insertafter(int x, node *ptr)
    {
        if (ptr == NULL)
        {
            cout << "not found!" << endl;
            return;
        }
        node *p = new node;
        p->data = x;
        p->next = ptr->next;
        ptr->next = p;
        if (ptr == last)
            last = p;
    }

    void deletenext(node *ptr)
    {
        node *p = ptr->next;
        if (p == ptr)
        {
            delete p;
            last = NULL;
            return;
        }
        ptr->next = p->next;
        if (p == last)
            last = ptr;
        delete p;
    }
};
int main()
{
    list LIST;
    LIST.insertfirst(1);
    LIST.insertfirst(2);
    LIST.insertfirst(3);
    LIST.insertend(0);
    LIST.print();
    cout << endl
         << "Size:" << LIST.size() << endl;
    LIST.deletefirst();
    LIST.deleteend();
    LIST.print();
    cout << endl
         << "Size:" << LIST.size() << endl;
}