#include <stdio.h>

int a[20][20], visited[20], q[20];
int n, front = 0, rear = -1;

void bfs(int v)
{
    int i;

    visited[v] = 1;
    q[++rear] = v;

    while (front <= rear)
    {
        v = q[front++];
        printf("%d\t", v);

        for (i = 1; i <= n; i++)
        {
            if (a[v][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                q[++rear] = i;
            }
        }
    }
}

int main()
{
    int i, j, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");

    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    for (i = 1; i <= n; i++)
        visited[i] = 0;

    printf("BFS Traversal:\n");
    bfs(start);

    return 0;
}