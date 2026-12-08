#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <queue>

#include "light.h"

// const std::string file = "examples/ex1.txt";
const std::string file = "input.txt";

Light parse_line(std::string line)
{
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string token;

    getline(stream, token, '-');
    int id = std::stoi(token);
    std::vector<int> connected;
    while(getline(stream, token, ','))
    {
        connected.push_back(std::stoi(token));
    }
    return Light(id, connected);
}

void add_to_grid(int id, int row, int col, std::vector<std::vector<int>>& grid, std::unordered_map<int, Light>& lights)
{
    // std::cout << "  Pushing " << id <<" to " << row << ", " << col << '\n';
    Light& l = lights.at(id);
    l.row = row;
    l.col = col;

    if(grid.size() <= row)
    {
        grid.push_back(std::vector<int>{});
    }
    grid[row].push_back(id);
}

int find_shared(int id1, int id2, const std::unordered_map<int, Light>& lights)
{
    Light l1 = lights.find(id1)->second;
    Light l2 = lights.find(id2)->second;
    for(int i : l1.connected)
    {
        for(int i2 : l2.connected)
        {
            if(i == i2 && lights.at(i).row == -1)
            {
                return i;
            }
        }
    }
    return -1;
}

int main()
{
    std::ifstream input(file);
    std::string line;
    std::unordered_map<int, Light> lights; 
    while(getline(input, line))
    {
        Light l = parse_line(line);
        lights.insert({l.id, l});
    }

    for(auto iter = lights.begin(); iter != lights.end(); ++iter)
    {
        Light l = iter->second;
        for(int id : l.connected)
        {
            // Add missing lights
            if(lights.find(id) == lights.end())
            {
                lights.insert({ id, Light(id, std::vector<int>{}) });
            }
            // Add missing connections
            auto new_light = lights.find(id);
            new_light->second.add_connection(iter->first);
        }
    }

    // find first corner
    Light corner;
    int found = 0;
    for(auto iter = lights.begin(); iter != lights.end(); ++iter)
    {
        Light l = iter->second;
        if(l.get_position() == "corner")
        {
            found = 1;
            corner = iter->second;
            break;
        }
    }
    if(!found)
    {
        std::cout << "No valid corner found\n";
        exit(1);
    }


    std::vector<std::vector<int>> grid;
    grid.push_back({});
    std::queue<int> q;
    add_to_grid(corner.id, 0, 0, grid, lights);
    int l2 = corner.connected[0];
    int l1 = corner.connected[1];
    add_to_grid(l1, 1, 0, grid, lights);
    q.push(l1);
    add_to_grid(l2, 0, 1, grid, lights);
    q.push(l2);

    while(!q.empty())
    {
        int id = q.front();
        q.pop();
        Light l = lights.find(id)->second;
        // std::cout << "working with light " << id << " at " << l.row <<',' <<l.col<<'\n';

        if(l.col == 0)
        {
            // std::cout << "   shared at " << l.row-1 << ',' << l.col+1 << '\n';
            int shared = find_shared(id, grid[l.row-1][l.col+1], lights);
            // std::cout << "   shared light id: " << shared << '\n';
            int alone = -1;
            for(int below : l.connected)
            {
                if(lights[below].row != -1 || below == shared)
                {
                    continue;
                }
                add_to_grid(below, l.row+1, l.col, grid, lights);
                q.push(below);
            }
            add_to_grid(shared, l.row, l.col+1, grid, lights);
            q.push(shared);
        }
        else
        {
            for(int beside : l.connected)
            {
                if(lights[beside].row != -1)
                {
                    continue;
                }
                add_to_grid(beside, l.row, l.col+1, grid, lights);
                q.push(beside);
            }
        }
    }

    int num_rows = grid.size();
    int num_cols = grid[0].size();
    int mid_id = grid[num_rows / 2][num_cols / 2];
    // std::cout << "Grid is " << num_rows << " by " << num_cols << '\n';
    std::cout << "Part 1: " << mid_id << '\n';    

    // std::cout << lights[1].coord_str() << '\n';
    // std::cout << lights[2].coord_str() << '\n';
    // std::cout << lights[3].coord_str() << '\n';

    // x = col + 20
    // y = -row + 66

    std::cout << "Part 2: " << lights[2026].col + 20 <<  "," << -lights[2026].row + 66 <<'\n';



}