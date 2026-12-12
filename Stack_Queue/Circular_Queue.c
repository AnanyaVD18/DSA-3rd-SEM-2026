
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int cqueue[MAX];
int f = -1, r = -1;

// Check whether Circular Queue is Full
int queuefull()
{
    if ((f == r + 1) || (f == 0 && r == MAX - 1))
        return 1;
    else
        return 0;
}

// Check whether Circular Queue is Empty
int queueempty()
{
    if (f == -1)
        return 1;
    else
        return 0;
}

// Insert an element into Circular Queue
void insert(int item)
{
    if (f == -1)
        f = 0;

    r = (r + 1) % MAX;
    cqueue[r] = item;

    printf("Element inserted successfully.\n");
}

// Delete an element from Circular Queue
int delete()
{
    int element;

    if (queueempty())
    {
        printf("Circular Queue is Underflow\n");
        return -1;
    }
    else
    {
        element = cqueue[f];

        if (f == r)
        {
            f = -1;
            r = -1;
        }
        else
        {
            f = (f + 1) % MAX;
        }

        return element;
    }
}

// Display Circular Queue elements
void display()
{
    int i;

    if (queueempty())
    {
        printf("Circular Queue is Empty\n");
    }
    else
    {
        printf("Circular Queue elements are:\n");

        for (i = f; i != r; i = (i + 1) % MAX)
        {
            printf("cqueue[%d] = %d\n", i, cqueue[i]);
        }

        printf("cqueue[%d] = %d\n", i, cqueue[i]);
    }
}

// Main function
int main()
{
    int item, ch;

    while (1)
    {
        printf("\n----- CIRCULAR QUEUE MENU -----\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Demonstrate Overflow\n");
        printf("5. Demonstrate Underflow\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                if (queuefull())
                {
                    printf("Circular Queue is Overflow\n");
                }
                else
                {
                    printf("Enter the item to be inserted: ");
                    scanf("%d", &item);
                    insert(item);
                }
                break;

            case 2:
                if (queueempty())
                {
                    delete();
                }
                else
                {
                    item = delete();
                    printf("The deleted element from Circular Queue is %d\n", item);
                }
                break;

            case 3:
                display();
                break;

            case 4:
                if (queuefull())
                    printf("Overflow condition demonstrated! Queue is Full.\n");
                else
                    printf("Queue is not Full. Insert elements until all positions are occupied.\n");
                break;

            case 5:
                if (queueempty())
                    delete();
                else
                    printf("Queue is not Empty. Delete all elements to demonstrate Underflow.\n");
                break;

            case 6:
                printf("Exiting Program...\n");
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
