#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define machine struct machine

machine{
    char name[4];

    int num_outputs;
    char output_names[30][4];
    machine* outputs[30];
};

void machine_init(machine* m);

void machine_free(machine* m);

void print_machine(machine m);

int update_recurr(machine* m, char* target);