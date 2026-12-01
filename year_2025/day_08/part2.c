#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define FILENAME "data.txt"
#define READ 256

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
    if (!data) {
        perror("fopen");
        return 1;
    }

    int max_boxes = 2;
    int num_boxes = 0;
    int (*positions)[3] = malloc(max_boxes*sizeof(*positions));
    if (!positions) {
        fprintf(stderr, "malloc positions failed\n");
        fclose(data);
        return 1;
    }

    // Read positions from file

    char line[READ];
    while(fgets(line, READ, data))
    {
        char* token;
        token = strtok(line, ",");
        if(!token) continue;

        positions[num_boxes][0] = atoi(token);
        token = strtok(NULL, ",");
        if(!token){
            printf("no Y coordinate\n");
            exit(1);
        }

        positions[num_boxes][1] = atoi(token);
        token = strtok(NULL, ",");
        if(!token){
            printf("no Z coordinate\n");
            exit(1);
        }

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
    printf("there are %d boxes\n", num_boxes);

    // Calculate distances between all boxes
    float** distances = malloc(num_boxes*sizeof(float*));
    if(!distances)
    {
        printf("distance malloc failure\n");
        exit(1);
    }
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

    int** groups = malloc(num_boxes*sizeof(int*));
    for(int i = 0; i < num_boxes; i++)
    {
        groups[i] = malloc((num_boxes+1)*sizeof(int));
        groups[i][0] = i;
        for(int j = 1; j < num_boxes+1; j++)
        {
            groups[i][j] = -1;
        }
    }

    printf("groups are started\n");

    int condition = 0;
    while(!condition)
    {
        int box1 = 0;
        int box2 = 0;
        float min_distance = 99999.0;
        // Find the next least distance
        for(int i = 0; i < num_boxes; i++)
        {
            for(int j = i+1; j < num_boxes; j++)
            {
                if(distances[i][j] == 0)
                {
                    continue;
                }
                if(distances[i][j] < min_distance)
                {
                    min_distance = distances[i][j];
                    box1 = i;
                    box2 = j;
                }
            }
        }
        distances[box1][box2] = 0;
        // printf("minimum distance between boxes %d and %d\n", box1, box2);

        // Find which groups have box 1 and 2
        int group1 = -1;
        int group2 = -1;
        for(int i = 0; i < num_boxes; i++)
        {
            for(int j = 0; j < num_boxes; j++)
            {
                if(groups[i][j] == box1)
                {
                    group1 = i;
                }
                if(groups[i][j] == box2)
                {
                    group2 = i;
                }
            }
        }
        if(group1 == -1 || group2 == -1)
        {
            printf("  cannot find group: %d, %d\n", group1, group2);
            exit(1);
        }
        // printf("  Box %d is in group %d\n", box1, group1);
        // printf("  Box %d is in group %d\n", box2, group2);
        if(group1 == group2)
        {
            // printf("  same group, skipping\n");
            continue;
        }
        // printf(" merging groups %d, %d\n", group1, group2);
        merge(groups[group1], groups[group2]);
        // empty old group
        for(int i = 0; i < num_boxes; i++)
        {
            groups[group2][i] = -1;
        }

        // printf("Group %d is now: ", group1);
        for(int i = 0; groups[group1][i] != -1; i++)
        {
            // printf("%d ", groups[group1][i]);
        }
        // printf("\n");

        // Check size of group1
        int size = 0;
        while(groups[group1][size] != -1) size++;
        if(size >= num_boxes)
        {
            printf("all boxes are in group %d\n", group1);
            printf("last two boxes + X coordinates:\n");
            printf("Box %d, X = %d\n", box1, positions[box1][0]);
            printf("Box %d, X = %d\n", box2, positions[box2][0]);
            printf("output value: %d\n", positions[box1][0] * positions[box2][0]);
            condition = 1;
        }
    }

    fclose(data);
    free(positions);
    for(int i = 0; i < num_boxes; i++)
    {
        free(distances[i]);
        free(groups[i]);
    }
    free(distances);
    free(groups);

}