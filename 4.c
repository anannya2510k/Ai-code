
#include <stdio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

char *locations[MAX] = {
    "Pharmacy",
    "Reception",
    "Corridor_A",
    "Ward_A",
    "Lift",
    "Corridor_B",
    "Patient_Room"
};

int bfsCount = 0;
int dfsCount = 0;

// BFS using Queue
void BFS(int start, int goal)
{
    int queue[MAX];
    int parent[MAX];

    int front = 0, rear = 0;
    int found = 0;

    for(int i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    queue[rear++] = start;
    visited[start] = 1;

    bfsCount = 0;

    printf("\nBFS Visited Locations: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%s ", locations[current]);
        bfsCount++;

        if(current == goal)
        {
            found = 1;
            break;
        }

        for(int i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 &&
               visited[i] == 0)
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

        printf("\nBFS Final Route: ");

        for(int i = count - 1; i >= 0; i--)
            printf("%s ", locations[path[i]]);
    }
    else
    {
        printf("\nNo route found!");
    }

    printf("\nBFS Nodes Explored: %d\n", bfsCount);
}

// DFS using Recursion
int dfsParent[MAX];
int dfsFound;

void DFSUtil(int current, int goal)
{
    if(dfsFound)
        return;

    visited[current] = 1;

    printf("%s ", locations[current]);
    dfsCount++;

    if(current == goal)
    {
        dfsFound = 1;
        return;
    }

    for(int i = 0; i < n; i++)
    {
        if(graph[current][i] == 1 &&
           visited[i] == 0)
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

    dfsCount = 0;
    dfsFound = 0;

    printf("\nDFS Visited Locations: ");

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

        printf("\nDFS Final Route: ");

        for(int i = count - 1; i >= 0; i--)
            printf("%s ", locations[path[i]]);
    }
    else
    {
        printf("\nNo route found!");
    }

    printf("\nDFS Nodes Explored: %d\n", dfsCount);
}

int main()
{
    int edges, u, v;
    int start = 0;
    int goal = 6;

    n = 7;

    // Initialize graph
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
            graph[i][j] = 0;
    }

    // Hospital connections
    edges = 8;

    int connections[8][2] = {
        {0,1},
        {0,2},
        {1,3},
        {1,4},
        {2,5},
        {3,6},
        {4,6},
        {5,6}
    };

    for(int i = 0; i < edges; i++)
    {
        u = connections[i][0];
        v = connections[i][1];

        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    printf("HOSPITAL MEDICINE DELIVERY ROBOT\n");

    printf("\nSource: %s", locations[start]);
    printf("\nDestination: %s\n", locations[goal]);

    BFS(start, goal);

    DFS(start, goal);

    printf("\n--- COMPARISON ---\n");

    printf("BFS Nodes Explored: %d\n", bfsCount);
    printf("DFS Nodes Explored: %d\n", dfsCount);

    if(bfsCount < dfsCount)
        printf("BFS explored fewer nodes.\n");
    else if(dfsCount < bfsCount)
        printf("DFS explored fewer nodes.\n");
    else
        printf("Both explored equal nodes.\n");

    return 0;
}
