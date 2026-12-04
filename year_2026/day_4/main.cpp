#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

// const std::string file = "examples/ex5.txt";
const std::string file = "input.txt";

int instructions_needed(std::string barcode)
{
    for(int instructions = 1; instructions <= barcode.size(); instructions++)
    {
        char i_list[instructions + 1];
        std::fill_n(i_list, instructions, '?');
        i_list[instructions] = '\0';

        int fail = 0;
        for(int i = 0; i < barcode.size(); i++)
        {
            if(i_list[i % instructions] == '?')
            {
                i_list[i % instructions] = barcode[i];
            }
            if(i_list[i % instructions] != barcode[i]
            && barcode[i] != '?')
            {
                fail = 1;
                break;
            }
        }
        if(fail)
        {
            continue;
        }
        return instructions;
    }
    std::cout << "ERROR: did not find valid instruction list\n";
    exit(1);
}

int main()
{
    std::ifstream input(file);
    std::string line;
    int total = 0;

    std::vector<char> full_code;
    while(getline(input, line))
    {
        // Grab full line for part 2
        for(char c : line)
        {
            full_code.push_back(c);
        }
        total += instructions_needed(line);
    }
    input.close();

    std::cout << "Part 1: " << total << "\n";
    int p2 = instructions_needed(std::string{ full_code.begin(), full_code.end() });
    std::cout << "Part 2: " << p2 << "\n";
}