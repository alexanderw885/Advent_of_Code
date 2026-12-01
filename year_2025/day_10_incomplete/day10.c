#include "machine.h"

#define FILENAME "data.txt"
#define READ 256



int main()
{
    FILE* data = fopen(FILENAME, "r");

    int max_mach = 2;
    int num_mach = 0;
    machine* mach = malloc(max_mach*sizeof(machine));

    char line[READ];
    while(fgets(line, READ, data))
    {
        char* token;

        // Read lights
        token = strtok(line, " ");
        if(!token)
        {
            printf("Could not read lights in line:\n%s", line);
            exit(1);
        }
        add_lights(&mach[num_mach], token);

        // Read buttons
        token = strtok(NULL, " ");
        if(!token)
        {
            printf("could not read first button in line:\n%s", line);
            exit(1);
        }
        mach[num_mach].num_buttons = 0;
        while(token[0] == '(')
        {
            // fill_array(mach[num_mach].buttons[mach[num_mach].num_buttons++], token, 9);
            mach[num_mach].buttons[mach[num_mach].num_buttons++] = arr_to_binary(token);
            token = strtok(NULL, " ");
        }
        if(!token)
        {
            printf("could not read joltage in line:\n%s", line);
            exit(1);
        }
        fill_array(mach[num_mach].joltage, token, 10);


        // Save machine, allocate space if needed
        num_mach++;
        if(num_mach >= max_mach)
        {
            max_mach *= 2;
            mach = realloc(mach, max_mach*sizeof(machine));
        }

    }
    printf("number of machines: %d\n", num_mach);

    /*
    PLAN:
    convert lights, buttons into binary representation
    to press a button, xor the state with the button

    the queue is a 2d array.
      row = place in queue
      col:
        [0] = state
        [1] = button to press
        [2] = number of buttons already pressed
        [3] = current button index



    BETTER PLAN: MEMOIZATION
    store each reached value, along with the number of buttons required to get there
    look into mapping functions in C
    */
    int SPACE = 10000; 
    int final_val = 0;  
    for(int m = 0; m < num_mach; m++)
    {
        printf("machine %d: %d buttons\n", m, mach[m].num_buttons);
        // initialize state
        int state[10];
        for(int i = 0; i < 10; i++) state[i] = 0;

        // set up queue
        int queue[SPACE][4];
        int head = 0;
        int tail = 0;
        for(int i=0; i < mach[m].num_buttons; i++)
        {
            if(mach[m].buttons[i] & mach[m].lights == 0)
            {
                continue;
            }
            queue[tail][0] = 0;
            queue[tail][1] = mach[m].buttons[i];
            queue[tail][2] = 0;
            queue[tail][3] = i;
            // printf("  adding to queue at %d: %d, %d, %d, %d\n", tail, queue[tail][0], queue[tail][1], queue[tail][2], queue[tail][3]);
            tail++;
        }

        int min_presses = 0;

        int max_tried = 20;
        int num_tried = 0;
        int* tried = malloc(max_tried*sizeof(int));
        while(head < tail)
        {
            int state = queue[head][0] ^ queue[head][1];
            if(state == mach[m].lights)
            {
                // printf("  it worked!\n");
                min_presses = queue[head][2] + 1;
                break;
            }
            int skip = 0;
            for(int i = 0; i < num_tried; i++)
            {
                if (state == tried[i])
                {
                    skip = 1;
                }
            }
            if(skip)
            {
                head++;
                continue;
            }
            for(int i = queue[head][3]+1; i < mach[m].num_buttons; i++)
            {
                queue[tail][0] = state;
                queue[tail][1] = mach[m].buttons[i];
                queue[tail][2] = queue[head][2] + 1;
                queue[tail][3] = queue[head][3];
                // printf("  adding to queue at %d: %d, %d, %d, %d\n", tail, queue[tail][0], queue[tail][1], queue[tail][2], queue[tail][3]);
                tail++;
                if(tail >= SPACE)
                {
                    printf("more space needed\n");
                    exit(1);
                }

                tried[num_tried++] = state;
                if(num_tried >= max_tried)
                {
                    max_tried *=2;
                    tried = realloc(tried, max_tried*sizeof(int));
                }
            }
            head++;
        }
        if(min_presses == 0)
        {
            printf("no value found for machine %d\n", m);
            exit(1);
        }
        final_val += min_presses;
    }

    printf("total presses: %d\n", final_val);
    // printf("done\n");
    // for(int i = 0; i < num_mach; i++)
    // {
    //     print_machine(mach[i]);
    // }

    free(mach);
}