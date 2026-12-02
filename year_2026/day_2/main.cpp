#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

const std::string file = "input.txt";

int increment(int x)
{
    return (x + 1) % 6;
}

void part1(std::string pattern)
{
    std::vector<char> pathway = {'r','o','y','g','b','v'};
    int travelled = 0;
    int position = 0;
    for (char c : pattern)
    {
        position = increment(position);
        travelled++;

        while(pathway[position] != c)
        {
            position = increment(position);
            travelled++;    
        }
    }
    std::cout <<"Part 1: " << travelled << std::endl;
}

void part2(std::string pattern)
{
    std::cout << pattern.length() * 6 - 5 << std::endl;
}

int main()
{
    std::ifstream input(file);
    std::string pattern;
    getline(input, pattern);
    input.close();

    part1(pattern);
    part2(pattern);
}