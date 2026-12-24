#include <stdio.h>

#define SIZE 10

struct Employee
{
    int id;
    char name[30];
    float salary;
};

struct Employee hash[SIZE] = {0};

void insert()
{
    struct Employee e;
    int index, i, pos;

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);

    if (e.id <= 0)
    {
        printf("Invalid Employee ID!\n");
        return;
    }

    index = e.id % SIZE;

    for (i = 0; i < SIZE; i++)
    {
        pos = (index + i) % SIZE;

        if (hash[pos].id == e.id)
        {
            printf("Employee ID already exists!\n");
            return;
        }
    }

    printf("Enter Employee Name: ");
    scanf(" %29[^\n]", e.name);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    for (i = 0; i < SIZE; i++)
    {
        pos = (index + i) % SIZE;

        if (hash[pos].id == 0)
        {
            hash[pos] = e;
            printf("Employee inserted at location %d\n", pos);
            return;
        }
    }

    printf("Hash table is full!\n");
}

void search()
{
    int id, index, i, pos;

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);

    index = id % SIZE;

    for (i = 0; i < SIZE; i++)
    {
        pos = (index + i) % SIZE;

        if (hash[pos].id == 0)
            break;

        if (hash[pos].id == id)
        {
            printf("\nEmployee Found!\n");
            printf("ID: %d\n", hash[pos].id);
            printf("Name: %s\n", hash[pos].name);
            printf("Salary: %.2f\n", hash[pos].salary);
            return;
        }
    }

    printf("Employee not found!\n");
}

void display()
{
    int i;

    printf("\nLocation\tID\tName\t\tSalary\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%d\t\t", i);

        if (hash[i].id == 0)
            printf("Empty\n");
        else
            printf("%d\t%s\t\t%.2f\n",
                   hash[i].id,
                   hash[i].name,
                   hash[i].salary);
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n--- Employee Record Management ---\n");
        printf("1. Insert Employee\n");
        printf("2. Search Employee\n");
        printf("3. Display Hash Table\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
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
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}