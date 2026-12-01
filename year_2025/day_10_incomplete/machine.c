#include "machine.h"

void add_lights(machine* m, char* input)
{
    m->lights = 0;
    if(input[0] != '[')
    {
        printf("invalid light string: %s\n", input);
        exit(1);
    }
    for(int i = 1; input[i] != ']'; i++)
    {
        if (input[i] == '#')
        {
            m->lights |= 1 << (i-1);
        }
    }
}

uint16_t arr_to_binary(char* arr)
{
    uint16_t output = 0;
    if(arr[0] != '[' && arr[0] != '(')
    {
        printf("invalid binary array: %s\n", arr);
        exit(1);
    }
    for(int i = 1; arr[i] != ']' && arr[i] != ')'; i++)
    {
        if(arr[i] >= '0' && arr[i] <= '9')
        {
            output |= 1 << (arr[i] - '0');
        }
    }
    return output;
}

void fill_array(int* arr, char* input, int max)
{
    int curr = 0;
    arr[curr] = 0;
    for(int i = 1; input[i] != ')' && input[i] != '}'; i++)
    {
        // printf("char %c\n", input[i]);
        if(input[i] == ',')
        {
            curr++;
            arr[curr] = 0;
            continue;
        }
        if(input[i] >= '0' && input[i] <= '9')
        {
            // printf("  adding %d to index %d\n", input[i] - '0', curr);
            arr[curr] = (10*arr[curr]) + (input[i] - '0');
        }

    }
    curr++;
    for(int i=curr; i<max; i++)
    {
        arr[i] = -1;
    }
    return;
}

void print_machine(machine m)
{
    // Print lights
    printf("[%d] ", m.lights);

    // Print buttons
    for(int i = 0; i < m.num_buttons; i++)
    {
        printf("(%d) ", m.buttons[i]);
    }


    // Print joltages
    printf("{%d", m.joltage[0]);
    int i = 1;
    while(m.joltage[i] != -1 && i < 10)
    {
        printf(",%d", m.joltage[i++]);
    }
    printf("}\n");
    return;
}