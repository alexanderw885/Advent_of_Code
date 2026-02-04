#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILENAME "data.txt"
#define SIZE 4096

unsigned long long int calc_num(unsigned long long int* n, int op, int range)
{
    if(op != 1 && op != 2)
    {
        printf("Invalid operation: %d\n", op);
        exit(1);
    }

    unsigned long long int out = 0;
    if(op == 1)
    {
        for(int i = 0; i < range; i++)
        {
            out += n[i];
        }
        return n[0] + n[1] + n[2] + n[3];
    }
    else if(op == 2)
    {
        out = 1;
        for(int i = 0; i < range; i++)
        {
            out *= n[i];
        }
    }
    printf("  result: %lld\n", out);
    return out;
}

int main()
{
    FILE* data = fopen(FILENAME, "r");

    char input[5][SIZE];
    int curr_row = 0;
    int curr_col = 0;
    int num_cols = 0;

    // Read file into array
    char c = fgetc(data);
    while(c != EOF)
    {
        if(c == '\n')
        {
            if(curr_col > num_cols)
            {
                num_cols = curr_col;
            }
            curr_row++;
            curr_col = 0;
            c = fgetc(data);
            continue;
        }

        input[curr_row][curr_col++] = c;

        c = fgetc(data);
    }
    printf("number of rows: %d\n", curr_row);
    printf("number of columns: %d\n", num_cols);

    unsigned long long total = 0;
    unsigned long long n[4];
    int curr_num = 0;
    int state = 0; // 1 = addition, 2 = multiplication
    for(int col = 0; col < num_cols; col++)
    {

        // new line, perform calculation
        if(input[0][col] == ' ' && input[1][col] == ' ' && input[2][col] == ' ' && input[3][col] == ' ')
        {
            total += calc_num(n, state, curr_num);
            continue;
        }

        // first line, get number
        if(input[4][col] == '*' || input[4][col] == '+')
        {
            printf("new line: %c\n", input[4][col]);
            curr_num = 0;
            n[0] = 0;
            n[1] = 0;
            n[2] = 0;
            n[3] = 0;
            if (input[4][col] == '*')
            {
                state = 2;
            }
            else
            {
                state = 1;
            }
        }
        if(input[0][col] != ' ')
            n[curr_num] = input[0][col] - '0';
        if(input[1][col] != ' ')
            n[curr_num] = (n[curr_num] * 10) + input[1][col] - '0';
        if(input[2][col] != ' ')
            n[curr_num] = (n[curr_num] * 10) + input[2][col] - '0';
        if(input[3][col] != ' ')
            n[curr_num] = (n[curr_num] * 10) + input[3][col] - '0';
        
        printf("  %lld\n", n[curr_num]);
        curr_num++;
    }

    total += calc_num(n, state, curr_num);
    printf("total: %lld\n", total);
}