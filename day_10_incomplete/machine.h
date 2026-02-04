#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

struct machine
{
    uint16_t lights;

    int num_buttons;
    int buttons[13];

    int num_joltage;
    int joltage[10];
};
#define machine struct machine

void add_lights(machine* m, char* input);

uint16_t arr_to_binary(char* input);

void fill_array(int* arr, char* input, int max_elem);

void print_machine(machine m);


