// reverse kardan link list 1 tarafe va 2 tarafe.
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
    node *first;
    list()
    {
        first = NULL;
    }

public:
    void reverse()
    {
        node *prev = NULL;
        node *q = first;
        while (q)
        {
            node *nxt = q->next;
            q->next = prev;
            prev = q;
            q = nxt;
        }
        first = prev;
    }
};

class dnode
{
    friend class dlist;
    int data;
    dnode *next;
    dnode *prev;
};

class dlist
{
    dnode *first;

public:
    dlist()
    {
        first = NULL;
    }
    void reverse()
    {
        dnode *q = first;
        dnode *last = NULL;
        while (q)
        {
            dnode *tmp = q->next;
            q->next = q->prev;
            q->prev = tmp;
            last = q;
            q = tmp;
        }
        first = last;
    }
};