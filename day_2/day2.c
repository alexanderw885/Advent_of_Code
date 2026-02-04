#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

long get_num(char* input, int *p)
{
    long out = atoll(input+*p);

    long count = out;
    while(count >= 10)
    {
        count /= 10;
        *p = *p + 1;

    }
    *p = *p + 2;
    return out;
}

int main()
{
    char* filename = "data.txt";
    FILE *data;
    data = fopen(filename, "r");

    char input[2048];
    fgets(input, 2048, data);
    
    int pointer = 0;
    long output = 0;

    while(pointer < 2048)
    {
        long lower = get_num(input, &pointer);
        long upper = get_num(input, &pointer);
        if (upper == 0)
            break;
        printf("%ld, %ld\n", lower, upper);
        
        for(long i = lower; i <= upper; i++)
        {
            char value[12];
            sprintf(value, "%ld", i);
            int len = strlen(value);

            // printf("\nvalue: %s\n", value);
            // printf("length: %d\n", len);

            // go through all possible divisors
            for(int d = 1; d <= len/2; d++)
            {
                if (len % d != 0)
                    continue;

                // printf("divisor: %d\n", d);
                
                int matching = 1;
                
                // Loop through characters 0, 1, 2,... d-1
                for(int c = 0; c < d; c++)
                {
                    char match_char = value[c];
                    // printf(" matching %c\n", match_char);
                    int s = c + d;
                    while (s < len)
                    {
                        // printf("  to %c\n", value[s]);
                        if(match_char != value[s])
                        {
                            matching = 0;
                            break;
                        }
                        s += d;
                    }
                }

                if(matching)
                {
                    printf("it's a match!: %ld\n", i);
                    output += i;
                    break;
                }
            }
        }
    }

    printf("final value: %ld\n", output);

}