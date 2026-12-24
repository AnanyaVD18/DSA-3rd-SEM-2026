
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct node
{
    int data;
    struct node *next;
};

struct node *hash[SIZE] = {NULL};

void insert()
{
    int key, index;
    struct node *temp, *newnode;

    printf("Enter the element: ");
    scanf("%d", &key);

    index = key % SIZE;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newnode->data = key;
    newnode->next = NULL;

    if (hash[index] == NULL)
    {
        hash[index] = newnode;
    }
    else
    {
        temp = hash[index];

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }

    printf("Element inserted at index %d\n", index);
}

void search()
{
    int key, index;
    struct node *temp;

    printf("Enter element to search: ");
    scanf("%d", &key);

    index = key % SIZE;
    temp = hash[index];

    while (temp != NULL)
    {
        if (temp->data == key)
        {
            printf("Element found\n");
            return;
        }

        temp = temp->next;
    }

    printf("Element not found\n");
}

void display()
{
    int i;
    struct node *temp;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%d: ", i);

        temp = hash[i];

        while (temp != NULL)
        {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Insert");
        printf("\n2. Search");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
