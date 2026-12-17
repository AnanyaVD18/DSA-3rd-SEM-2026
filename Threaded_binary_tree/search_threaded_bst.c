#include <stdio.h>
#include <stdlib.h>

struct node {
int data;
struct node *left, *right;
int lthread, rthread;
};

struct node *root = NULL;

void insert(int key) {
struct node *ptr = root, *par = NULL, *temp;

while (ptr != NULL) {
    if (key == ptr->data) {
        printf("Duplicate element not allowed.\n");
        return;
    }

    par = ptr;

    if (key < ptr->data) {
        if (ptr->lthread == 0)
            ptr = ptr->left;
        else
            break;
    } else {
        if (ptr->rthread == 0)
            ptr = ptr->right;
        else
            break;
    }
}

temp = (struct node *)malloc(sizeof(struct node));
temp->data = key;
temp->lthread = 1;
temp->rthread = 1;

if (par == NULL) {
    root = temp;
    temp->left = NULL;
    temp->right = NULL;
} else if (key < par->data) {
    temp->left = par->left;
    temp->right = par;
    par->lthread = 0;
    par->left = temp;
} else {
    temp->left = par;
    temp->right = par->right;
    par->rthread = 0;
    par->right = temp;
}

}

void search(int key) {
struct node *ptr = root;

while (ptr != NULL) {
    if (key == ptr->data) {
        printf("%d found in the tree.\n", key);
        return;
    }

    if (key < ptr->data) {
        if (ptr->lthread == 0)
            ptr = ptr->left;
        else
            break;
    } else {
        if (ptr->rthread == 0)
            ptr = ptr->right;
        else
            break;
    }
}

printf("%d not found in the tree.\n", key);

}

int main() {
int n, i, value, key;

printf("Enter number of elements: ");
scanf("%d", &n);

printf("Enter elements:\n");
for (i = 0; i < n; i++) {
    scanf("%d", &value);
    insert(value);
}

printf("Enter element to search: ");
scanf("%d", &key);

search(key);

return 0;

}