#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using std::vector;

const std::string file = "input.txt";

int main()
{
    std::ifstream input(file);
    vector<vector<int>> trees;
    std::string line;

    while(getline(input, line))
    {
        vector<int> row;
        for(char c : line)
        {
            if(c == '#')
            {
                row.push_back(1);
            }
            else
            {
                row.push_back(0);
            }
        }
        trees.push_back(row);
    }

    
    float squares = 0;
    for(int row1 = 0; row1 < trees.size(); row1++)
    {
        for(int col1 = 0; col1 < trees[0].size(); col1++)
        {
            if(!trees[row1][col1])
            {
                continue;
            }
            for(int row2 = row1; row2 <trees.size(); row2++)
            {
                for(int col2 = col1 + 1; col2 < trees[0].size(); col2++)
                {
                    if(!trees[row2][col2])
                    {
                        continue;
                    }

                    int distance[] = {row2 - row1, col2 - col1};
                    int rotated[] = {distance[1], -distance[0]};
                    int p3[] = {row1 + rotated[0], col1 + rotated[1]};
                    int p4[] = {row2 + rotated[0], col2 + rotated[1]};
                    if(p3[0] < 0 or p3[0] >= trees.size()
                    || p4[0] < 0 or p4[0] >= trees.size()
                    || p3[1] < 0 or p3[1] >= trees[0].size()
                    || p4[1] < 0 or p4[1] >= trees[0].size())
                    {
                        continue;
                    }
                    if(trees[p3[0]][p3[1]]
                    && trees[p4[0]][p4[1]])
                    {
                        squares++;
                    }
                }
            }
        }
    }
    std::cout << squares << std::endl;
}