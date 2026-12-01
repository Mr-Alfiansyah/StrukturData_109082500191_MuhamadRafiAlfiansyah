#include "bstree.h"

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    if (x < root->info)
    {
        return findNode(x, root->left);
    }
    return findNode(x, root->right);
}

void printInorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

void printPreorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    cout << root->info << " - ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " - ";
}
