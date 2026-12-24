#include <stdio.h>
#include <stdlib.h>

struct node
{
    int info;
    struct node *lt, *rt;
};

typedef struct node *NODE;

NODE createNode(int item)
{
    NODE temp;
    temp = (NODE)malloc(sizeof(struct node));

    if (temp == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    temp->info = item;
    temp->lt = temp->rt = NULL;

    return temp;
}

NODE insert(NODE root, int item)
{
    if (root == NULL)
        return createNode(item);

    if (item < root->info)
        root->lt = insert(root->lt, item);

    else if (item > root->info)
        root->rt = insert(root->rt, item);

    else
        printf("Duplicate element\n");

    return root;
}

NODE search(NODE root, int key)
{
    if (root == NULL || root->info == key)
        return root;

    if (key < root->info)
        return search(root->lt, key);

    return search(root->rt, key);
}

NODE findMin(NODE root)
{
    while (root->lt != NULL)
        root = root->lt;

    return root;
}

NODE deleteNode(NODE root, int key)
{
    NODE temp;

    if (root == NULL)
        return root;

    if (key < root->info)
        root->lt = deleteNode(root->lt, key);

    else if (key > root->info)
        root->rt = deleteNode(root->rt, key);

    else
    {
        if (root->lt == NULL)
        {
            temp = root->rt;
            free(root);
            return temp;
        }

        else if (root->rt == NULL)
        {
            temp = root->lt;
            free(root);
            return temp;
        }

        temp = findMin(root->rt);

        root->info = temp->info;

        root->rt = deleteNode(root->rt, temp->info);
    }

    return root;
}

void inorder(NODE root)
{
    if (root != NULL)
    {
        inorder(root->lt);
        printf("%d\t", root->info);
        inorder(root->rt);
    }
}

int main()
{
    NODE root = NULL;
    int choice, item, key;

    while (1)
    {
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Search");
        printf("\n4. Display");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &item);

                root = insert(root, item);
                break;

            case 2:
                printf("Enter element to delete: ");
                scanf("%d", &key);

                if (search(root, key) != NULL)
                {
                    root = deleteNode(root, key);
                    printf("Element deleted\n");
                }
                else
                    printf("Element not found\n");

                break;

            case 3:
                printf("Enter element to search: ");
                scanf("%d", &key);

                if (search(root, key) != NULL)
                    printf("Element found\n");
                else
                    printf("Element not found\n");

                break;

            case 4:
                printf("Inorder Traversal: ");
                inorder(root);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}