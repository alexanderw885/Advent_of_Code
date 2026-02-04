#include <stdlib.h>
#include <stdio.h>

#define SIZE 200
#define FILENAME "data.txt"

int get_neighbors(int table[SIZE][SIZE], int row, int col)
{
    if(table[row][col] == 0) 
        return 0;

    int sum = 0;
    for(int i = row - 1; i <= row + 1; i++)
    {
        if(i < 0)
            continue;

        for(int j = col - 1; j <= col + 1; j++)
        {
            if(j < 0)
                continue;

            if(table[i][j] > 0)
                sum++;
        }
    }
    return sum; // does count itself, otherwise it's possible to get zero neighbors
}

int main()
{
    FILE* data = fopen(FILENAME, "r");

    char line[SIZE];
    int table[SIZE][SIZE];

    // initializing arrays
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            table[i][j] = -1;
        }
    }

    // Reading data into table
    int rows = 0;
    while(fgets(line, SIZE, data))
    {
        for(int j = 0; line[j] == '.' || line[j] == '@'; j++)
        {
            if (line[j] == '@')
                table[rows][j] = 1;
            else
                table[rows][j] = 0;
        }
        rows++;
    }

    // Getting number of columns
    int cols = 0;
    while(table[0][cols] != -1) cols++;
    
    int count = 0;
    int old_count = -1;
    while(old_count != count)
    {
        old_count = count;

        for(int i = 0; i < rows; i++)
        {
            for(int j = 0; j < cols; j++)
            {
                int n = get_neighbors(table, i, j);
                if (n == 0)
                {
                    continue;
                }
                else if (n < 5)
                {
                    table[i][j] = 0;
                    count++;
                }
                else
                {
                    table[i][j] == n;
                }
            }
        } 
        
        printf("%d + %d = %d\n", old_count, count-old_count, count);
    }


    // // Printing the table
    // for(int i  = 0; i < rows; i++)
    // {
    //     for(int j = 0; j < cols; j++)
    //     {
    //         if(table[i][j] == 0)
    //             printf(".");
    //         else if (table[i][j] < 5)
    //             printf("x");
    //         else
    //             printf("@");
    //         // else printf("%d ", table[i][j]);
    //     }
    //     printf("\n");
    // }

}