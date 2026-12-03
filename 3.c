
#include <stdio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

// BFS using Queue
void BFS(int start, int goal)
{
    int queue[MAX];
    int front = 0, rear = 0;

    int parent[MAX];
    int found = 0;

    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%d ", current);

        if(current == goal)
        {
            found = 1;
            break;
        }

        for(int i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if(found)
    {
        int path[MAX], count = 0;
        int temp = goal;

        while(temp != -1)
        {
            path[count++] = temp;
            temp = parent[temp];
        }

        printf("\nBFS Evacuation Path: ");

        for(int i = count - 1; i >= 0; i--)
            printf("%d ", path[i]);
    }
    else
    {
        printf("\nNo path found!");
    }

    printf("\n");
}

// DFS using Recursion
int dfsParent[MAX];
int dfsFound;

void DFSUtil(int current, int goal)
{
    if(dfsFound)
        return;

    visited[current] = 1;

    printf("%d ", current);

    if(current == goal)
    {
        dfsFound = 1;
        return;
    }

    for(int i = 0; i < n; i++)
    {
        if(graph[current][i] == 1 && visited[i] == 0)
        {
            dfsParent[i] = current;

            DFSUtil(i, goal);

            if(dfsFound)
                return;
        }
    }
}

void DFS(int start, int goal)
{
    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
        dfsParent[i] = -1;
    }

    dfsFound = 0;

    printf("\nDFS Traversal: ");

    DFSUtil(start, goal);

    if(dfsFound)
    {
        int path[MAX], count = 0;
        int temp = goal;

        while(temp != -1)
        {
            path[count++] = temp;
            temp = dfsParent[temp];
        }

        printf("\nDFS Evacuation Path: ");

        for(int i = count - 1; i >= 0; i--)
            printf("%d ", path[i]);
    }
    else
    {
        printf("\nNo path found!");
    }

    printf("\n");
}

int main()
{
    int edges, u, v;
    int start, goal;

    printf("Enter number of buildings: ");
    scanf("%d", &n);

    // Initialize graph
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
            graph[i][j] = 0;
    }

    printf("Enter number of corridors: ");
    scanf("%d", &edges);

    printf("Enter connected buildings:\n");

    for(int i = 0; i < edges; i++)
    {
        scanf("%d %d", &u, &v);

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("Enter source building: ");
    scanf("%d", &start);

    printf("Enter safe assembly building: ");
    scanf("%d", &goal);

    BFS(start, goal);

    DFS(start, goal);

    printf("\n\nComparison:");
    printf("\nBFS finds the shortest path in terms of edges.");
    printf("\nDFS finds a path but does not guarantee shortest path.");

    return 0;
}
