#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILENAME "data.txt"
#define SIZE 64

int main()
{
    FILE* data = fopen(FILENAME, "r");

    int max_size = 128;
    int curr_index = 0;
    long long** ranges = (long long**)malloc(max_size * sizeof(long long*));

    char line[SIZE];

    // Read ranges
    while(fgets(line, SIZE, data))
    {
        if (line[0] == '\n')
        {
            break;
        }
        char* token;
        token = strtok(line, "-");
        long long low = atoll(token);
        token = strtok(NULL, "-");
        long long high = atoll(token);

        int skip = 0;
        // If range overlaps with other range, remove overlap
        for(int i = 0; i < curr_index; i++)
        {
            // Low is in range, high is not
            if (ranges[i][0] <= low && ranges[i][1] >= low && ranges[i][1] < high)
            {
                low = ranges[i][1]+1;
            }
            // High is in range, low is not
            else if (ranges[i][0] <= high && ranges[i][1] >= high && ranges[i][0] > low)
            {
                high = ranges[i][0]-1;
            }
            // New range is entirely in old range
            else if (ranges[i][0] <= low && ranges[i][1] >= high)
            {
                skip = 1;
            }
            // Old range is entirely in new range
            else if (ranges[i][0] >= low && ranges[i][1] <= high)
            {
                ranges[i][0] = low;
                ranges[i][1] = high;
                skip = 1;
            }
        }

        if (skip == 1)
        {
            continue;
        }

        // If fully new range, add it to list
        ranges[curr_index] = malloc(2*sizeof(long long));
        ranges[curr_index][0] = low;
        ranges[curr_index][1] = high;
        curr_index++;

        // allocate more space if needed
        if(curr_index >= max_size)
        {
            max_size *= 2;
            ranges = realloc(ranges, max_size*sizeof(long long*));
        }
    }

    int num_fresh = 0;
    while(fgets(line, SIZE, data))
    {
        long long id = atoll(line);
        for(int i = 0; i < curr_index; i++)
        {
            if(id >= ranges[i][0] && id <= ranges[i][1])
            {
                num_fresh++;
                break;
            }
        }
    }
    printf("there are %d fresh ingredients\n", num_fresh);

    long long size = 0;
    for(int i = 0; i < curr_index; i++)
    {
        size += (ranges[i][1]-ranges[i][0]+1);
        // printf("%lld-%lld: %lld\n", ranges[i][0], ranges[i][1], ranges[i][1]-ranges[i][0]+1);
    }
    printf("there are %lld possible values\n", size);

    //deallocating ranges array
    for(int i = 0; i < curr_index; i++)
    {
        free(ranges[i]);
    }
    free(ranges);
}