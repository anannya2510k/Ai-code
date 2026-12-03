
#include <stdio.h>
#include <stdlib.h>

#define N 6

char nodes[N] = {'S', 'A', 'B', 'C', 'D', 'G'};

int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {2, 0, 0, 2, 7, 0},
    {4, 0, 0, 0, 3, 0},
    {0, 2, 0, 0, 0, 5},
    {0, 7, 3, 0, 0, 2},
    {0, 0, 0, 5, 2, 0}
};

int h[N] = {7, 6, 4, 5, 2, 0};

int g[N], parent[N];
int open[N], closed[N];
int openCount = 0, closedCount = 0;

int findNode(int node[], int count, int x)
{
    for(int i = 0; i < count; i++)
        if(node[i] == x)
            return i;

    return -1;
}

void display()
{
    printf("OPEN: ");

    for(int i = 0; i < openCount; i++)
    {
        int x = open[i];
        printf("%c(%d) ", nodes[x], g[x] + h[x]);
    }

    printf("\nCLOSED: ");

    for(int i = 0; i < closedCount; i++)
        printf("%c ", nodes[closed[i]]);

    printf("\n\n");
}

void AStar(int start, int goal)
{
    for(int i = 0; i < N; i++)
    {
        g[i] = 9999;
        parent[i] = -1;
    }

    g[start] = 0;
    open[openCount++] = start;

    int iteration = 1;

    while(openCount > 0)
    {
        // Find node with minimum f value
        int min = 0;

        for(int i = 1; i < openCount; i++)
        {
            if(g[open[i]] + h[open[i]] <
               g[open[min]] + h[open[min]])
            {
                min = i;
            }
        }

        int current = open[min];

        // Remove from OPEN
        for(int i = min; i < openCount - 1; i++)
            open[i] = open[i + 1];

        openCount--;

        printf("Iteration %d\n", iteration++);
        printf("Selected Node: %c\n", nodes[current]);

        // Goal test
        if(current == goal)
        {
            closed[closedCount++] = current;
            display();

            printf("Goal Reached!\n");

            int path[N], count = 0;
            int temp = goal;

            while(temp != -1)
            {
                path[count++] = temp;
                temp = parent[temp];
            }

            printf("Shortest Path: ");

            for(int i = count - 1; i >= 0; i--)
                printf("%c ", nodes[path[i]]);

            printf("\nTotal Travel Time: %d minutes\n",
                   g[goal]);

            return;
        }

        closed[closedCount++] = current;

        // Explore neighboring nodes
        for(int i = 0; i < N; i++)
        {
            if(graph[current][i] > 0)
            {
                int newG = g[current] + graph[current][i];

                if(newG < g[i])
                {
                    g[i] = newG;
                    parent[i] = current;

                    // Remove from CLOSED if present
                    int pos = findNode(closed, closedCount, i);

                    if(pos != -1)
                    {
                        for(int j = pos; j < closedCount - 1; j++)
                            closed[j] = closed[j + 1];

                        closedCount--;
                    }

                    // Add to OPEN if not already present
                    if(findNode(open, openCount, i) == -1)
                        open[openCount++] = i;
                }
            }
        }

        display();
    }

    printf("No path found!\n");
}

int main()
{
    int start = 0;  // S
    int goal = 5;   // G

    printf("EMERGENCY AMBULANCE DISPATCH\n");
    printf("A* HEURISTIC SEARCH\n\n");

    AStar(start, goal);

    return 0;
}
