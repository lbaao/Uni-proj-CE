// Sakhtar BST tree
#include <iostream>
using namespace std;

class node
{
    friend class BST;

private:
    int data;
    node *left;
    node *right;
};

class BST
{
    node *root;
    void inorderPrint(node *p)
    {
        if (p == 0)
            return;

        inorderPrint(p->left);
        cout << p->data << "-";
        inorderPrint(p->right);
    }

public:
    BST()
    {
        root = 0;
    }
    BST(int value)
    {
        root = new node;
        root->data = value;
        root->left = 0;
        root->right = 0;
    }
    void destroy(node *p)
    {
        if (p == 0)
            return;
        destroy(p->left);
        destroy(p->right);
        delete p;
    }
    ~BST()
    {
        destroy(root);
    }
    void insert(int value)
    {

        node *p = new node;
        p->data = value;
        p->left = 0;
        p->right = 0;
        if (root == 0)
        {
            root = p;
            return;
        }
        node *current = root;
        node *parent = 0;
        while (current != 0)
        {
            parent = current;

            if (value < current->data)
            {
                current = current->left;
            }
            else if (value > current->data)
            {
                current = current->right;
            }
            else
            {
                delete p;
                return;
            }
        }
        if (value < parent->data)
        {
            parent->left = p;
        }
        else
        {
            parent->right = p;
        }
    }
    node *findMin(node *p)
    {
        while (p->left != 0)
        {
            p = p->left;
        }

        return p;
    }
    node *deleteNode(node *p, int value)
    {
        if (p == 0)
            return 0;

        if (value < p->data)
        {
            p->left = deleteNode(p->left, value);
        }

        else if (value > p->data)
        {
            p->right = deleteNode(p->right, value);
        }

        else
        {
            if (p->left == 0 && p->right == 0)
            {
                delete p;
                return 0;
            }

            else if (p->left == 0)
            {
                node *temp = p->right;
                delete p;
                return temp;
            }

            else if (p->right == 0)
            {
                node *temp = p->left;
                delete p;
                return temp;
            }

            else
            {
                node *temp = findMin(p->right);
                p->data = temp->data;
                p->right = deleteNode(p->right, temp->data);
            }
        }

        return p;
    }

    void del(int value)
    {
        root = deleteNode(root, value);
    }
    void print()
    {
        inorderPrint(root);
        cout << endl;
    }
};

int main()
{
    BST tree(100);

    tree.insert(50);
    tree.insert(150);
    tree.insert(25);
    tree.insert(12);
    tree.insert(92);
    tree.insert(146);
    tree.del(50);
    tree.print();
    return 0;
}