#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILENAME "test.txt"
#define READ 10

int main()
{

    FILE* data = fopen(FILENAME, "r");
    char line[READ+1];

    int max_cols = 1;
    int** nums = (int**)malloc(3*sizeof(int*));
    for(int i = 0; i < 3; i++)
    {
        nums[i] = (int*)calloc(max_cols, sizeof(int));
    }
    char* operators = (char*)calloc(max_cols, sizeof(char));

    int rows = 0;
    int cols = 0;
    char* token = NULL;
    char last_token[7] = "";
    while(fgets(line, READ, data))
    {
        printf("new read: %s\n", line);
        token = strtok(line, " ");

        while(token != NULL)
        {
            // check if token is a number
            if(token[0] - '0' >= 0 && token[0] - '0' <= 9)
            {
                printf("  %d to %d, %d\n", atoi(token), rows, cols);
                nums[rows][cols++] = atoi(token);
            }
            // Check if token is an operator
            if(token[0] == '+' || token[0] == '*')
            {
                printf("  -%c- ", token[0]);
                operators[cols++] = token[0];
            }
            // if the end of a line, increase row value
            for(int i = 0; i < READ+1; i++)
            {
                if(token[i] == '\n')
                {
                    printf("  new row\n");
                    rows++;
                    cols = 0;
                    break;
                }
                if(token[i] == '\0')
                {
                    printf("last char: %c\n", token[i-1]);
                    exit(0);
                    break;
                }
            }

            // If needed, allocate more space
            if(cols <= max_cols)
            {
                max_cols *= 2;
                for(int i = 0; i < 3; i++)
                {
                    nums[i] = (int*)realloc(nums[i], max_cols*sizeof(int));
                }
                operators = (char*)realloc(operators, max_cols*sizeof(char));
            }

            strncpy(last_token, token, 6);
            token = strtok(NULL, " ");
        }

    }

    printf("\n");
    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            printf("%d ", nums[i][j]);
        }
        printf("\n");
    }
    for(int i = 0; i < cols; i++)
    {
        printf("%c ", operators[i]);
    }
    printf("\n");

    printf("%d, %d\n", rows, cols);


    //free memory
    for(int i = 0; i < rows; i++)
    {
        free(nums[i]);
    }
    free(nums);
    free(operators);
}