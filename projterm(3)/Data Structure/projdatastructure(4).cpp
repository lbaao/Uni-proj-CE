// Sakhtar AVL tree
#include <iostream>

using namespace std;

class node
{
    friend class tree;
    int data;
    int height;
    node *left;
    node *right;
};

class tree
{
    node *root;

    int height(node *p)
    {
        if (!p)
            return 0;
        return p->height;
    }

    void update(node *p)
    {
        int l = height(p->left);
        int r = height(p->right);
        p->height = (l > r ? l : r) + 1;
    }

    void rotateright(node *&p)
    {
        node *q = p->left;
        p->left = q->right;
        q->right = p;
        update(p);
        update(q);
        p = q;
    }

    void rotateleft(node *&p)
    {
        node *q = p->right;
        p->right = q->left;
        q->left = p;
        update(p);
        update(q);
        p = q;
    }

    void balance(node *&p)
    {
        update(p);
        int diff = height(p->left) - height(p->right);
        if (diff > 1)
        {
            if (height(p->left->left) < height(p->left->right))
                rotateleft(p->left);
            rotateright(p);
        }
        else if (diff < -1)
        {
            if (height(p->right->right) < height(p->right->left))
                rotateright(p->right);
            rotateleft(p);
        }
    }

    void insert(node *&p, int x)
    {
        if (!p)
        {
            p = new node;
            p->data = x;
            p->height = 1;
            p->left = p->right = NULL;
            return;
        }
        if (x < p->data)
            insert(p->left, x);
        else if (x > p->data)
            insert(p->right, x);
        balance(p);
    }

    void remove(node *&p, int x)
    {
        if (!p)
            return;
        if (x < p->data)
            remove(p->left, x);
        else if (x > p->data)
            remove(p->right, x);
        else if (p->left && p->right)
        {
            node *q = p->right;
            while (q->left)
                q = q->left;
            p->data = q->data;
            remove(p->right, q->data);
        }
        else
        {
            node *q = p;
            p = p->left ? p->left : p->right;
            delete q;
            return;
        }
        balance(p);
    }

public:
    tree()
    {
        root = NULL;
    }

    ~tree()
    {
        while (root)
            deletenode(root->data);
    }

    void insertnode(int x)
    {
        insert(root, x);
    }

    void deletenode(int x)
    {
        remove(root, x);
    }
};

int main()
{
    tree t;
    int n, x;

    cout << "count: ";
    cin >> n;
    cout << "data: ";
    for (int i = 0; i < n && cin >> x; i++)
        t.insertnode(x);

    cout << "\ndelete: ";
    if (cin >> x)
        t.deletenode(x);
}