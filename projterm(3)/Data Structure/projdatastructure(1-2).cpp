// link list chand jomlei(+,*).
#include <iostream>
using namespace std;

class node
{
    friend class list;
    int zarib;
    int power;
    node *next;
};

class list
{
    node *first;
    void append(node *&last, int z, int po)
    {
        if (z == 0)
            return;
        node *p = new node;
        p->zarib = z;
        p->power = po;
        p->next = NULL;
        if (!first)
            first = p;
        else
            last->next = p;
        last = p;
    }

public:
    list()
    {
        first = NULL;
    }

    ~list()
    {
        while (first)
        {
            node *p = first->next;
            delete first;
            first = p;
        }
    }

    void insert(int z, int po)
    {
        if (z == 0)
            return;
        node *p = first;
        node *q = NULL;
        while (p && p->power > po)
        {
            q = p;
            p = p->next;
        }
        if (p && p->power == po)
        {
            p->zarib += z;
            if (p->zarib == 0)
            {
                if (q)
                    q->next = p->next;
                else
                    first = p->next;
                delete p;
            }
            return;
        }
        node *n = new node;
        n->zarib = z;
        n->power = po;
        n->next = p;
        if (q)
            q->next = n;
        else
            first = n;
    }

    void print()
    {
        if (!first)
        {
            cout << "0";
            return;
        }
        for (node *p = first; p; p = p->next)
        {
            if (p != first && p->zarib > 0)
                cout << "+";
            cout << p->zarib;
            if (p->power != 0)
                cout << "x^" << p->power;
        }
    }
    list add(list &b)
    {
        list r;
        node *last = NULL;
        node *p = first, *q = b.first;
        while (p && q)
        {
            if (p->power > q->power)
            {
                r.append(last, p->zarib, p->power);
                p = p->next;
            }
            else if (p->power < q->power)
            {
                r.append(last, q->zarib, q->power);
                q = q->next;
            }
            else
            {
                r.append(last, p->zarib + q->zarib, p->power);
                p = p->next;
                q = q->next;
            }
        }
        for (; p; p = p->next)
            r.append(last, p->zarib, p->power);
        for (; q; q = q->next)
            r.append(last, q->zarib, q->power);
        return r;
    }

    list multiply(list &b)
    {
        list r;
        for (node *p = first; p; p = p->next)
            for (node *q = b.first; q; q = q->next)
                r.insert(p->zarib * q->zarib, p->power + q->power);
        return r;
    }
};

int main()
{
    list a;
    a.insert(3, 3);
    a.insert(-2, 2);
    a.insert(5, 1);
    a.insert(4, 0);
    cout << "a = ";
    a.print();
    cout << endl
         << endl;
    list b;
    b.insert(2, 3);
    b.insert(1, 2);
    b.insert(-5, 1);
    b.insert(7, 0);
    cout << "b = ";
    b.print();
    cout << endl
         << endl;
    cout << "*TEST*" << endl;
    a.insert(1, 2);
    a.insert(0, 10);
    cout << "a = ";
    a.print();
    cout << endl;
    list sum = a.add(b);
    cout << "a = ";
    a.print();
    cout << endl;
    cout << "b = ";
    b.print();
    cout << endl;
    cout << "a+b = ";
    sum.print();
    cout << endl;
    list multy = a.multiply(b);
    cout << "a*b = ";
    multy.print();
    cout << endl;
}