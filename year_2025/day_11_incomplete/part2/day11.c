#include "machine.h"

#define FILENAME "data.txt"
#define READ 256

int main()
{
    FILE* data = fopen(FILENAME, "r");

    char line[READ];

    int max_mach = 2;
    int num_mach = 0;
    machine* mach = malloc(max_mach*sizeof(machine));

    while(fgets(line, READ, data))
    {
        machine_init(&mach[num_mach]);
        
        // Get machine name
        char* token;
        token = strtok(line, " ");
        if(!token)
        {
            printf("Could not read token in line: %s\n", line);
            exit(1);
        }
        strncpy(mach[num_mach].name, token, 3);

        // Get machine outputs
        int num_outputs = 0;
    
        token = strtok(NULL, " ");
        while(token)
        {
            strncpy(mach[num_mach].output_names[num_outputs++], token, 3);
            token = strtok(NULL, " ");
        }
        mach[num_mach].num_outputs = num_outputs;

        // allocate more space as needed
        num_mach++;
        if(num_mach >= max_mach)
        {
            max_mach *= 2;
            mach = realloc(mach, max_mach*sizeof(machine));
        }
    }
    fclose(data);

    // make "out" machine
    machine_init(&mach[num_mach]);
    strncpy(mach[num_mach].name, "out", 3);
    int out_i = num_mach++;
    // Find indices of important machines
    int you_i;
    int svr_i;
    int fft_i;
    int dac_i;
    for(int i=0; i<num_mach; i++)
    {
        if(!strncmp("you", mach[i].name, 3))
        {
            you_i = i;
        }
        if(!strncmp("svr", mach[i].name, 3))
        {
            svr_i = i;
        }
        if(!strncmp("fft", mach[i].name, 3))
        {
            fft_i = i;
        }
        if(!strncmp("dac", mach[i].name, 3))
        {
            dac_i = i;
        }
    }

    // convert output names into proper outputs
    for(int m = 0; m < num_mach; m++)
    {
        int curr_out = 0;
        // For each output name
        for(int i = 0; i < mach[m].num_outputs; i++)
        {
            char name[4];
            strncpy(name, mach[m].output_names[i], 4);

            // if a machine matches that name
            for(int j = 0; j < num_mach; j++)
            {
                if (!strncmp(name, mach[j].name, 3))
                {
                    mach[m].outputs[curr_out++] = &mach[j];
                    break;
                }
            }
        }
    }

    /*
    IDEA
    go through graph to give every machine a depth value, MINIMUM number of jumps from 
    vertex v to out might need to add input array to each machine, might not

    then only search from start up to the depth of the target machine each time.
    */


    // printf("paths from you to out: %d\n", update_recurr(&mach[you_i], "out"));

    // for(int i = 0; i < num_mach; i++)
    // {
    //     print_machine(mach[i]);
    // }

    for(int i = 0; i < num_mach; i++)
    {
        machine_free(&mach[i]);
    }
    free(mach);
}