#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include "../Eigen/Dense"
using Eigen::Vector2;

const std::string file = "examples/ex7.txt";

std::string vec2string(Vector2<int> vec)
{
    return "(" + std::to_string(vec.x()) + "," + std::to_string(vec.y()) + ")";
}

int main()
{
    std::ifstream input(file);
    std::string line;
    std::vector<Vector2<int>> trees;


    int row = 0;
    while(getline(input, line))
    {
        int col = 0;

        for(char c : line)
        {
            if(c == '#')
            {   
                trees.push_back(Vector2<int>(row, col));
            }
            col++;
        }
            row++;
    }
    input.close();

    std::cout << trees.size() << " trees\n";

    int num_squares = 0;
    for(int i = 0; i < trees.size() - 1; i++)
    {
        if (i % 10 == 0)
        {
            std::cout << i << "\n";
        }
        Vector2<int> tree1 = trees[i];
        for(int j = i+1; j < trees.size(); j++)
        {
            Vector2<int> tree2 = trees[j];
            Vector2<int> distance = tree2 - tree1;
            Vector2<int> rotated(distance.y(), -distance.x());
            if(std::find(trees.begin(), trees.end(), tree1 + rotated) == trees.end()
            || std::find(trees.begin(), trees.end(), tree2 + rotated) == trees.end())
            {
                continue;
            }
            // std::cout << vec2string(tree1) << std::endl;
            // std::cout << vec2string(tree2) << std::endl;
            // std::cout << vec2string(tree1 + rotated) << std::endl;
            // std::cout << vec2string(tree2 + rotated) << std::endl << std::endl;
            num_squares++;
        }
    }
    num_squares /= 2; // Correct double counting
    std::cout << num_squares << std::endl;
    // for(auto vec : trees)
    // {
    //     std::cout << vec2string(vec) << "\n";
    // }
}