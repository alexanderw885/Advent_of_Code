#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iterator>

// const std::string file = "examples/ex1.txt";
const std::string file = "input.txt";

char get_char(std::string word, long long int index)
{
    if(index < word.size())
    {
        return(word[index]);
    }
    int iter = 0;
    long long int sum = word.size()-1;
    while(sum < index)
    {
        iter++;
        sum += iter;
    }
    long long int diff = sum - index;
    long long int next_index = iter + diff - 1;
    return get_char(word, next_index);
}

int main()
{
    std::ifstream input(file);

    std::string word;
    long long int pass_start;
    int pass_length;

    std::vector<std::string> tokens{std::istream_iterator<std::string>(input), 
                                std::istream_iterator<std::string>()};

    word = tokens[1];
    pass_start = std::stoi(tokens[4]);
    pass_length = std::stoi(tokens[7]);

    std::string out;
    for(long long int i = pass_start - 1; i < pass_start + pass_length - 1; i++)
    {
        out += get_char(tokens[1], i);
    }
    std::cout << "Part 1: " << out << "\n";

    pass_start += 100000000000000;
    out = "";
    for(long long int i = pass_start - 1; i < pass_start + pass_length - 1; i++)
    {
        out += get_char(tokens[1], i);
    }
    std::cout << "Part 2: " << out << "\n";
}