#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

const std::string file = "input.txt";

int vec_has(std::vector<std::pair<int, int>> vec, std::pair<int, int> pair)
{
    for(auto p : vec)
    {
        if(p.first == pair.first && p.second == pair.second)
            return 1;
    }
    return 0;
}

int main()
{
    std::ifstream input(file);
    std::string line;
    std::vector<std::vector<int>> trees;

    while(getline(input, line))
    {
        int col = 0;
        std::vector<int> row_trees;

        for(char c : line)
        {
            if(c == '#')
            {   
                row_trees.push_back(col);
            }
            col++;
        }
            trees.push_back(row_trees);
    }
    input.close();


    // Convert list of tree locations into pairs
    std::vector<std::vector<std::pair<int, int>>> pairs;
    for(auto row : trees)
    {
        std::vector<std::pair<int, int>> row_pairs;

        if(row.size() < 2)
        {
            pairs.push_back(row_pairs);
            continue;
        }
        for(int i = 0; i < row.size() - 1; i++)
        {
            for(int j = i+1; j < row.size(); j++)
            {
                row_pairs.push_back(std::pair(row[i], row[j]));
            }
        }
        pairs.push_back(row_pairs);
    }

    int num_squares = 0;
    for(int row = 0; row < pairs.size(); row++)
    {
        for(auto pair : pairs[row])
        {
            int diff = pair.second - pair.first;
            if(row + diff >= pairs.size())
            {
                continue;
            }
            if(vec_has(pairs[row+diff], pair))
            {
                num_squares++;
            }
        }
    }
    std::cout << "Part 1: " << num_squares << "\n";

    // for(auto row : pairs)
    // {
    //     for(std::pair<int, int> pair : row)
    //     {
    //         std::cout << "(" << pair.first << "," << pair.second << "), ";
    //     }
    //     std::cout << "\n";
    // }
}