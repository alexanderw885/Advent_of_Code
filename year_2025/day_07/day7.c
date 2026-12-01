#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILENAME "data.txt"
#define READ 256

int main()
{
    FILE* file = fopen(FILENAME, "r");

    char line[READ];

    // create and initialize state to 0
    long state[READ + 1];
    for(int i = 0; i < READ; i++)
    {
        state[i] = 0;
    }
    long splits = 0;

    while(fgets(line, READ, file))
    {
        printf("\n");
        for(int i = 0; i < READ && line[i] != '\0'; i++)
        {
            // New lazer
            if(line[i] == 'S')
            {
                state[i] = 1;
                splits += 1;
            }
            // Split lazer
            else if (line[i] == '^')
            {
                if (state[i] >= 1)
                {
                    splits += state[i];
                    printf("adding %ld to splits\n", state[i]);
                    if(i != 0)
                    {
                        state[i-1] += state[i];
                    }
                    if(i != READ-1)
                    {
                        state[i+1] += state[i];
                    }
                    state[i] = 0;
                }
            }
        }
    }
    printf("%ld\n", splits);
}


// 158783188548 is too low
// 177599836952 is too low
// 40999072541589 is right