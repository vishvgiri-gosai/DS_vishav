
#include <stdio.h>

#define SIZE 11

int graph[SIZE][SIZE] = {
    {0,1,1,0,1,1,1,0,0,0,0},
    {1,0,0,0,1,0,0,1,0,0,0},
    {1,0,0,0,1,0,0,0,1,0,0},
    {0,0,0,0,0,1,1,1,0,0,1},
    {1,1,1,0,0,0,0,0,0,0,0},
    {1,0,0,1,0,0,0,1,0,0,0},
    {1,0,0,1,0,0,0,0,0,1,0},
    {0,1,0,1,0,1,0,0,0,0,0},
    {0,0,1,0,0,0,0,0,0,1,0},
    {0,0,0,0,0,0,1,0,1,0,1},
    {0,0,0,1,0,0,0,0,0,1,0}
};

int visited[SIZE];
char vertex[SIZE] = {'A','B','C','D','E','F','G','H','I','J','K'};

void BFS(int start)
{
    int queue[SIZE];
    int front = 0, rear = 0;
    int i, current;

    for(i = 0; i < SIZE; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        current = queue[front++];
        printf("%c ", vertex[current]);

        for(i = 0; i < SIZE; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
}

void DFS(int start)
{
    int i;

    visited[start] = 1;
    printf("%c ", vertex[start]);

    for(i = 0; i < SIZE; i++)
    {
        if(graph[start][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

int main()
{
    int start;

    printf("Enter starting vertex (A-K): ");
    char ch;
    scanf(" %c", &ch);

    start = ch - 'A';

    if(start < 0 || start >= SIZE)
    {
        printf("Invalid Vertex");
        return 0;
    }

    BFS(start);

    for(int i = 0; i < SIZE; i++)
        visited[i] = 0;

    printf("\nDFS Traversal: ");
    DFS(start);

    return 0;
}