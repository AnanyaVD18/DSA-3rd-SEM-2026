#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

typedef struct node *NODE;

NODE createNode(int item)
{
    NODE temp;
    temp = (NODE)malloc(sizeof(struct node));

    temp->data = item;
    temp->left = NULL;
    temp->right = NULL;

    return temp;
}

NODE createTree(NODE root, int item)
{
    NODE queue[100], temp;
    int front = 0, rear = 0;

    NODE newnode = createNode(item);

    if (root == NULL)
        return newnode;

    queue[rear++] = root;

    while (front < rear)
    {
        temp = queue[front++];

        if (temp->left == NULL)
        {
            temp->left = newnode;
            return root;
        }
        else
            queue[rear++] = temp->left;

        if (temp->right == NULL)
        {
            temp->right = newnode;
            return root;
        }
        else
            queue[rear++] = temp->right;
    }

    return root;
}

void levelOrder(NODE root)
{
    NODE queue[100], temp;
    int front = 0, rear = 0;

    if (root == NULL)
    {
        printf("Binary Tree is Empty");
        return;
    }

    queue[rear++] = root;

    printf("Level Order Traversal: ");

    while (front < rear)
    {
        temp = queue[front++];

        printf("%d ", temp->data);

        if (temp->left != NULL)
            queue[rear++] = temp->left;

        if (temp->right != NULL)
            queue[rear++] = temp->right;
    }
}

int main()
{
    NODE root = NULL;
    int choice, n, item, i;

    while (1)
    {
        printf("\n\n1. Create Binary Tree");
        printf("\n2. Level Order Traversal");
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
                    root = createTree(root, item);
                }

                printf("Binary Tree created successfully");
                break;

            case 2:
                levelOrder(root);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice");
        }
    }

    return 0;
}