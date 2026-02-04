#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define FILENAME "data.txt"
#define NUM_PAIRS 1000
#define READ 256

int group(int* p1, int*p2)
{
    for(int i = 0; p1[i] != -1; i++)
    {
        for(int j = 0; p2[j] != -1; j++)
        {
            if (p1[i] == p2[j]) return 1;
        }
    }
    return 0;
}

void merge(int*p1, int*p2)
{
    int num_elem = 0;
    while(p1[num_elem] != -1) num_elem++;

    for(int j = 0; p2[j] != -1; j++)
    {
        // Check if item is in p1
        int in = 0;
        for(int i = 0; p1[i] != -1; i++)
        {
            if (p1[i] == p2[j])
            {
                in = 1;
                break;
            }
        }
        if(in) continue;
        p1[num_elem++] = p2[j];
    }
}

int main()
{
    FILE* data = fopen(FILENAME, "r");

    int max_boxes = 2;
    int num_boxes = 0;
    int (*positions)[3] = malloc(max_boxes*sizeof(*positions));

    // Read positions from file

    char line[READ];
    while(fgets(line, READ, data))
    {
        char* token;
        token = strtok(line, ",");
        if(token == NULL)
            continue;
        positions[num_boxes][0] = atoi(token);
        token = strtok(NULL, ",");
        positions[num_boxes][1] = atoi(token);
        token = strtok(NULL, ",");
        positions[num_boxes][2] = atoi(token);
        num_boxes++;

        // Allocate more space as needed
        if(num_boxes >= max_boxes)
        {
            max_boxes *= 2;
            positions = realloc(positions, max_boxes*sizeof(*positions));
        }
    }

    printf("file is read\n");

    // Calculate distances between all boxes
    float** distances = malloc(num_boxes*sizeof(float*));
    for(int i = 0; i < num_boxes; i++)
    {
        distances[i] = malloc(num_boxes*sizeof(float));
    }

    for(int i = 0; i < num_boxes; i++)
    {
        for(int j = i+1; j < num_boxes; j++)
        {
            float t0 = pow((float)(positions[i][0]) - (float)(positions[j][0]), 2);
            float t1 = pow((float)(positions[i][1]) - (float)(positions[j][1]), 2);
            float t2 = pow((float)(positions[i][2]) - (float)(positions[j][2]), 2);
            distances[i][j] = sqrt(t0 + t1 + t2);
        }
    }

    printf("distance is calculated\n");

    // Find least pairs in order
    int pairs[NUM_PAIRS][NUM_PAIRS];
    // initialize to 0
    for(int i = 0; i < NUM_PAIRS; i++)
    {
        for(int j = 0; j < NUM_PAIRS; j++)
        {
            pairs[i][j] = -1;
        }
    }
    for(int p = 0; p < NUM_PAIRS; p++)
    {
        int bi = 0;
        int bj = 1;
        float min = 999999.0;
        for(int i = 0; i < num_boxes; i++)
        {
            for(int j = i+1; j < num_boxes; j++)
            {
                if(distances[i][j] == 0)
                {
                    continue;
                }
                if(distances[i][j] < min)
                {
                    min = distances[i][j];
                    bi = i;
                    bj = j;
                }
            }
        }
        pairs[p][0] = bi;
        pairs[p][1] = bj;
        distances[bi][bj] = 0;
    }
    printf("pairs are found\n");

    // Group together pairs
    int  changed = 1;
    while(changed)
    {
        changed = 0;
        for(int i = 0; i < NUM_PAIRS; i++)
        {
            for(int j = i+1; j < NUM_PAIRS; j++)
            {
                if(group(pairs[i], pairs[j]))
                {
                    merge(pairs[i], pairs[j]);
                    // empty j
                    printf("merging groups %d and %d\n", i, j);
                    for(int r = 0; pairs[j][r] != -1; r++)
                    {
                        pairs[j][r] = -1;
                    }
                    changed = 1;
                }
            }
        }
    }

    printf("done merging\n");

    // Find 3 biggest groups
    long val = 1;
    for(int iter = 0; iter < 3; iter++)
    {
        int big_i = -1;
        int biggest = 0;
        for(int i = 0; i < NUM_PAIRS; i++)
        {
            int j = 0;
            while(pairs[i][j] != -1) j++;
            if(j > biggest)
            {
                biggest = j;
                big_i = i;
            }
        }
        printf("biggest: %d\n", biggest);
        val *= biggest;
        for(int j = 0; j < NUM_PAIRS; j++)
        {
            pairs[big_i][j] = -1;
        }
    }
    printf("final value: %ld\n", val);

    fclose(data);
    free(positions);
    // Free distances
    for(int i = 0; i < num_boxes; i++)
    {
        free(distances[i]);
    }
    free(distances);
}