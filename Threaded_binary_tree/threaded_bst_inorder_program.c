#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

typedef struct node *NODE;

NODE root = NULL;

NODE insert(NODE root, int key)
{
    NODE ptr = root, par = NULL, temp;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Duplicate element\n");
            return root;
        }

        par = ptr;

        if (key < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    temp = (NODE)malloc(sizeof(struct node));

    temp->data = key;
    temp->lthread = 1;
    temp->rthread = 1;

    if (par == NULL)
    {
        temp->left = NULL;
        temp->right = NULL;
        root = temp;
    }
    else if (key < par->data)
    {
        temp->left = par->left;
        temp->right = par;
        par->lthread = 0;
        par->left = temp;
    }
    else
    {
        temp->right = par->right;
        temp->left = par;
        par->rthread = 0;
        par->right = temp;
    }

    return root;
}

void inorder(NODE root)
{
    NODE ptr = root;

    if (ptr == NULL)
    {
        printf("Tree is empty");
        return;
    }

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;

            while (ptr != NULL && ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    int choice, n, i, item;

    while (1)
    {
        printf("\n1. Create Threaded Binary Tree");
        printf("\n2. Inorder Traversal");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);

                root = NULL;

                printf("Enter elements: ");

                for (i = 0; i < n; i++)
                {
                    scanf("%d", &item);
                    root = insert(root, item);
                }

                printf("Threaded Binary Tree created");
                break;

            case 2:
                printf("Inorder Traversal: ");
                inorder(root);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice");
        }
    }

    return 0;
}