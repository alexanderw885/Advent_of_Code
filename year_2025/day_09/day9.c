#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FILENAME "data.txt"
#define READ 256
#define ll long long int


int is_valid(int c1, int c2, int(*tiles)[2], int** map)
{
    // Return 1 to do part 1
    // return 1;

    int min_w = tiles[c1][0];
    int max_w = tiles[c2][0];
    int w_dist = abs(tiles[c1][0] - tiles[c2][0]);
    int w_dir = (max_w>min_w)? 1 : -1;

    int min_h = tiles[c1][1];
    int max_h = tiles[c2][1];
    int h_dist = abs(tiles[c1][1] - tiles[c2][1]);
    int h_dir = (max_h > min_h)? 1 : -1;

    for(int w = 0; w <= w_dist; w++)
    {
        for(int h = 0; h < h_dist; h++)
        {
            if(!map[min_w+(w*w_dir)][min_h+(h*h_dir)])
            {
                return 0;
            }
        }
    }
    return 1;
}


int comp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}


int main()
{
    FILE* data = fopen(FILENAME, "r");
    if(!data)
    {
        printf("Could not open file %s\n", FILENAME);
        exit(1);
    }

    int max_tiles = 2;
    int num_tiles = 0;
    ll (*tiles)[2] = malloc(max_tiles*sizeof(*tiles));
    if(!tiles)
    {
        printf("error allocating data for tiles\n");
        exit(1);
    }

    char line[READ];
    while(fgets(line, READ, data))
    {
        char* token;
        char* delim = ",";
        token = strtok(line, delim);
        if(!token)
        {
            printf("error reading first number in line: %s\n", line);
            exit(1);
        }
        tiles[num_tiles][0] = atoll(token);
        token = strtok(NULL, delim);
        if(!token)
        {
            printf("error reading second number in line: %s\n", line);
            exit(1);
        }
        tiles[num_tiles][1] = atoll(token);

        num_tiles++;
        if(num_tiles >= max_tiles)
        {
            max_tiles *= 2;
            tiles = realloc(tiles, max_tiles*sizeof(*tiles));
            if(!tiles)
            {
                printf("error reallocating tiles\n");
                exit(1);
            }
        }
    }

    // Compress the space taken by tiles to make it easier to search
    int (*compressed)[2] = malloc(max_tiles*sizeof(*compressed));
    if(!compressed)
    {
        printf("error allocating data for compressed\n");
        exit(1);
    }
    ll* rows = malloc(max_tiles*sizeof(ll));
    ll* cols = malloc(max_tiles*sizeof(ll));
    if(!rows || !cols)
    {
        printf("error allocating data for rows or columns\n");
        exit(1);
    }
    for(int i = 0; i < num_tiles; i++)
    {
        rows[i] = tiles[i][0];
        cols[i] = tiles[i][1];
    }
    qsort(rows, num_tiles, sizeof(ll), comp);
    qsort(cols, num_tiles, sizeof(ll), comp);
    for(int i = 0; i < num_tiles; i++)
    {
        int r = 0;
        int c = 0;
        for(int j = 0; j < num_tiles; j++)
        {
            if(tiles[i][0] == rows[j] && !r)
            {
                compressed[i][0] = j;
                r = 1;
            }
            if(tiles[i][1] == cols[j] && !c)
            {
                compressed[i][1] = j;
                c = 1;
            }
            if(r && c)
            {
                break;
            }
        }
    }
    free(rows);
    free(cols);

    // Create intersect map
    int map_size = num_tiles;
    int** intersect_map = malloc(map_size*sizeof(int*));
    if(!intersect_map)
        {
            printf("Error allocating intersect map\n");
            exit(1);
        }
    for(int i = 0; i < map_size; i++)
    {
        intersect_map[i] = malloc(map_size*sizeof(int));
        if(!intersect_map[i])
        {
            printf("Error allocating row %d\n", i);
            exit(1);
        }
        for(int j = 0; j < map_size; j++)
        {
            intersect_map[i][j] = 0;
        }
    }

    // Define outline of the tile's shape
    for(int i = 0; i < num_tiles; i++)
    {
        int min_w = compressed[i][0];
        int max_w = compressed[(i+1)%num_tiles][0];
        int w_dist = abs(compressed[i][0] - compressed[(i+1)%num_tiles][0]);
        int w_dir = (max_w>min_w)? 1 : -1;

        int min_h = compressed[i][1];
        int max_h = compressed[(i+1)%num_tiles][1];
        int h_dist = abs(compressed[i][1] - compressed[(i+1)%num_tiles][1]);
        int h_dir = (max_h > min_h)? 1 : -1;
        for(int i = 0; i <= w_dist; i++)
        {
            for(int j = 0; j <= h_dist; j++)
            {
                intersect_map[min_w+(i*w_dir)][min_h+(j*h_dir)] = 1;
            }
        }
    }

    // Print before filling in
    // for(int row = 0; row < map_size; row++)
    // {
    //     for(int col = 0; col < map_size; col++)
    //     {
    //         printf("%d", intersect_map[row][col]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");

    for(int col = 0; col < map_size; col++)
    {
        int in = 0;
        for(int row = 0; row < map_size; row++)
        {
            if (intersect_map[row][col])
            {
                in = !in;
            }
            else
            {
                intersect_map[row][col]=in;
            }
        }
    }

    // Print after filling in
    // for(int row = 0; row < map_size; row++)
    // {
    //     for(int col = 0; col < map_size; col++)
    //     {
    //         printf("%d", intersect_map[row][col]);
    //     }
    //     printf("\n");
    // }

    // Loop through all possible pairs
    int best_pair[2] = {-1,-1};
    ll best_area = -1;
    for(int i = 0; i < num_tiles; i++)
    {
        for(int j = i+2; j < num_tiles; j++)
        {
            if(is_valid(i, j, compressed, intersect_map))
            {
                ll width = abs(tiles[i][0] - tiles[j][0]) + 1;
                ll height = abs(tiles[i][1] - tiles[j][1]) + 1;
                ll area = width * height;
                if(area > best_area)
                {
                    best_area = area;
                    best_pair[0] = i;
                    best_pair[1] = j;
                }
            }
        }
    }
    printf("Tile 1: %lld, %lld\n", tiles[best_pair[0]][0], tiles[best_pair[0]][1]);
    printf("Tile 2: %lld, %lld\n", tiles[best_pair[1]][0], tiles[best_pair[1]][1]);
    printf("Area: %lld\n", best_area);

    for(int i = 0; i < map_size; i++)
    {
        free(intersect_map[i]);
    }
    free(intersect_map);
    free(tiles);
    free(compressed);
}

// Part 1: 4763040296
// Part 2: 1396494456 is correct, even though my code is very wrong