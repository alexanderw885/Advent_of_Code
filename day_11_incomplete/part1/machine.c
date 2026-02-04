#include "machine.h"
#include <math.h>

void machine_init(machine* m)
{
    m->num_outputs = 0;
    return;
}

void machine_free(machine* m)
{
    return;
}

int update_recurr(machine* m, char* target)
{
    if(!strncmp(target, m->name, 3))
    {
        return 1;
    }

    int paths = 0;
    for(int i = 0; i < m->num_outputs; i++)
    {
        paths += update_recurr(m->outputs[i], target);
    }
    return paths;
}

void print_machine(machine m)
{
    printf("%s:", m.name);

    for(int i = 0; i < m.num_outputs; i++)
    {
        printf(" %s", m.outputs[i]->name);
    }

    printf("\n");
    return;
}