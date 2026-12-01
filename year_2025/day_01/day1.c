#include <stdlib.h>
#include <stdio.h>
#include <string.h>


void main()
{
    char* filename = "data.txt";
    FILE *data;
    data = fopen(filename, "r");

    char line[100];
    int lock = 50;
    int combination = 0;
    
    while(fgets(line, 100, data))
    {
        int val = atoi(line+1);
        int oldlock = lock;
        
        if (line[0] == 'L')
            val *= -1;

        int step = 1;
        if (val < 0)
            step = -1;

        while(val != 0)
        {
            lock += step;

            lock = lock % 100;
            if (lock == 0)
                combination++;
            val -= step;
        }
    }
    printf("combination: %d\n", combination);
}