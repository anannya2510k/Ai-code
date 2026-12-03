
#include <stdio.h>
#include <limits.h>

#define N 4
char b[4][4];

void display()
{
    for(int i=0;i<4;i++)
    {
        for(int j=0;j<4;j++)
            printf("|%c",b[i][j]);
        printf("|\n");
    }
    printf(" 1 2 3 4\n");
}

int drop(int c,char p)
{
    for(int i=3;i>=0;i--)
        if(b[i][c]==' ')
        {
            b[i][c]=p;
            return i;
        }
    return -1;
}

int win(char p)
{
    int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            if(b[i][j]==p)
                for(int k=0;k<4;k++)
                {
                    int x=i+2*d[k][0];
                    int y=j+2*d[k][1];

                    if(x>=0 && x<4 && y>=0 && y<4 &&
                       j+d[k][1]>=0 && j+d[k][1]<4 &&
                       i+d[k][0]>=0 && i+d[k][0]<4 &&
                       b[i+d[k][0]][j+d[k][1]]==p &&
                       b[x][y]==p)
                        return 1;
                }
    return 0;
}

int minimax(int depth,int max)
{
    if(win('O')) return 10-depth;
    if(win('X')) return depth-10;
    if(depth==6) return 0;

    int best=max?INT_MIN:INT_MAX;

    for(int j=0;j<4;j++)
    {
        int r=drop(j,max?'O':'X');
        if(r==-1) continue;

        int s=minimax(depth+1,!max);
        b[r][j]=' ';

        if(max && s>best) best=s;
        if(!max && s<best) best=s;
    }
    return best;
}

int main()
{
    int c;
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            b[i][j]=' ';

    while(1)
    {
        display();
        printf("Enter column (1-4): ");
        scanf("%d",&c);

        if(c<1 || c>4 || drop(c-1,'X')==-1)
        {
            printf("Invalid move!\n");
            continue;
        }

        if(win('X'))
        {
            display();
            printf("You win!\n");
            break;
        }

        int full=1;
        for(int j=0;j<4;j++)
            if(b[0][j]==' ') full=0;

        if(full)
        {
            printf("Draw!\n");
            break;
        }

        int best=INT_MIN,bc=-1;

        for(int j=0;j<4;j++)
        {
            int r=drop(j,'O');
            if(r==-1) continue;

            int s=minimax(1,0);
            b[r][j]=' ';

            if(s>best)
            {
                best=s;
                bc=j;
            }
        }

        if(bc==-1) break;

        drop(bc,'O');
        printf("Computer chose column %d\n",bc+1);

        if(win('O'))
        {
            display();
            printf("Computer wins!\n");
            break;
        }

        full=1;
        for(int j=0;j<4;j++)
            if(b[0][j]==' ') full=0;

        if(full)
        {
            display();
            printf("Draw!\n");
            break;
        }
    }

    return 0;
}
