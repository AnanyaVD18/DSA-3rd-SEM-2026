
#include <stdio.h> 
#include <stdlib.h>
struct node
{
int data;
struct node *left, *right;
};
typedef struct node *NODE;
// Create a new node
NODE createNode(int item)
{
NODE temp = (NODE)malloc(sizeof(struct node));
temp->data = item; 
temp->left = NULL; 
temp->right =NULL;
return temp;
}
// Insert node in level order
NODE createTree(NODE root, int item)
{
NODE queue[100], temp; 
int front = 0, rear = 0;
NODE newnode = createNode(item);
if (root == NULL) 
return newnode;
queue[rear++] = root; while (front < rear)
{
temp = queue[front++];
if (temp->left == NULL)
{
temp->left = newnode; 
return root;
}
else
queue[rear++] = temp->left;
if(temp->right == NULL)
{
temp->right = newnode; 
return root;
}
else
queue[rear++] = temp->right;
}
return root;
}
// Preorder: Root Left Right 
void preorder(NODE root)
{
if (root != NULL)
{
printf("%d ", root->data); 
preorder(root->left); 
preorder(root->right);
}
}
// Inorder: Left Root Right 
void inorder(NODE root)
{
if (root != NULL)
{
inorder(root->left); 
printf("%d ", root->data); 
inorder(root->right);
}
}
// Postorder: Left Right Root 
void postorder(NODE root) {
if (root != NULL)
{
postorder(root->left); 
postorder(root->right); 
printf("%d ", root->data);
}
}
int main()
{
NODE root = NULL;
int choice, n, item, i;
while (1)
{
printf("\n\n1. Create Binary Tree"); 
printf("\n2. Preorder Traversal"); 
printf("\n3. Inorder Traversal"); 
printf("\n4. Postorder Traversal"); 
printf("\n5. Exit");
printf("\nEnter your choice:"); 
scanf("%d", &choice);
switch (choice)
{
case 1:
printf("Enter number of nodes:"); 
scanf("%d", &n);
root = NULL;
printf("Enter elements:"); 
for (i = 0; i < n; i++)
{
scanf("%d", &item);
root = createTree(root, item);
}
printf("Binary Tree created successfully"); 
break;
case 2:
printf("Preorder:"); 
preorder(root); 
break;
case 3:
printf("Inorder:"); inorder(root); 
break;
case 4:
printf("Postorder:"); 
postorder(root); 
break;
case 5:
exit(0);
default:
printf("Invalid choice");
}
}
return 0;
}
