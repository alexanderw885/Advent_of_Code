#include <stdlib.h>
#include <stdio.h>

#define READ_SIZE 128

int is_int(char c)
{
    return((int)c >= 48 && (int)c <=57);
}

void sort(char* list, char* output)
{
    // get length of intput list
    int len = 0;
    while(is_int(list[len])) len++;
    if(len <= 1)
        return;
    int pivot = list[len-1];
    char* left = calloc(len, sizeof(char));
    char* right = calloc(len, sizeof(char));
    int left_i = 0;
    int right_i = 0;

    for(int i = 0; i < len-1; i++)
    {
        if(!is_int(list[i]))
        {
            break;
        }
        if(list[i] > pivot)
        {
            left[left_i++] = list[i];
        }
        else
        {
            right[right_i++] = list[i];
        }
    }


    sort(left, left);
    sort(right, right);
    int i = 0;
    int out_i = 0;
    while(is_int(left[i]))
    {
        output[out_i++] = left[i++];
    }
    output[out_i++] = (char)pivot;
    i = 0;
    while(is_int(right[i]))
    {
        output[out_i++] = right[i++];
    }
    free(left);
    free(right);
    return;
}

int main()
{
    char* filename = "data.txt";
    FILE* data = fopen(filename, "r");
    char line[READ_SIZE];

    long sum = 0;
    while (fgets(line, READ_SIZE, data))
    {
        if(!is_int(line[0]))
        {
            break;
        }

        int len = 0;
        while(is_int(line[len])) len++;
        
        int num_size = 12;
        int start = 0;
        char* line_val = malloc(num_size*sizeof(char));;        

        // find best number
        for(int i = 0; i < num_size; i++)
        {

            int next_j = -1;
            char next_val = -1;

            // search for ith number in list
            for(int j = start; j < len - num_size+i+1; j++)
            {
                // printf("%c", line[j]);
                if(line[j] > next_val)
                {
                    next_j = j;
                    next_val = line[j];
                }
            }
            start = next_j+1;
            line_val[i] = next_val;
        }
        printf("%ld\n", atol(line_val));
        sum += atol(line_val);
    }
    fclose(data);
    printf("sum: %ld\n", sum);
}