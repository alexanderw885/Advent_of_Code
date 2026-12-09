#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "location.h"

// const std::string file = "examples/ex4.txt";
const std::string file = "input.txt";

std::vector<int> find(std::string id, std::unordered_map<std::string, Location>& locations, std::unordered_set<std::string>& visited)
{
    visited.insert(id);
    if(locations.find(id) != locations.end())
    {
        Location& loc = locations.at(id);
        if(loc.type == "found")
        {
            return {loc.coords[0], loc.coords[1]};
        }
        if(loc.type == "relative")
        {
            std::vector<int> relative_coords = find(loc.relative_to[0], locations, visited);
            loc.coords[0] = relative_coords[0] + loc.offset[0];
            loc.coords[1] = relative_coords[1] + loc.offset[1];
            loc.type = "found";
            return {loc.coords[0], loc.coords[1]};
        }
        if(loc.type == "between")
        {
            std::vector<int> relative0 = find(loc.relative_to[0], locations, visited);
            std::vector<int> relative1 = find(loc.relative_to[1], locations, visited);
            loc.coords[0] = (relative0[0] + relative1[0]) / 2;
            loc.coords[1] = (relative0[1] + relative1[1]) / 2;
            loc.type = "found";
            return {loc.coords[0], loc.coords[1]};
        }
        return locations.at(id).get_coords(locations);
    }
    else
    {

    }
    return {-1, -1};
}

int main()
{
    std::ifstream input(file);
    std::string line;
    std::unordered_map<std::string, Location> locations;
    while(getline(input, line))
    {
        Location l = Location(line);
        locations.insert({l.name, l});
    }
    std::unordered_set<std::string> visited{};
    std::vector<int> output1 = find("SHOVEL", locations, visited);
    std::cout << "Part 1: " << output1[0] << ',' << output1[1] << '\n';

    // std::unordered_set<std::string> visitedP2{};
    // std::vector<int> output2 = find("X", locations, visitedP2);
    // std::cout << "Part 2: " << output2[0] << ',' << output2[1] << '\n';



    // for(auto iter = locations.begin(); iter != locations.end(); ++iter)
    // {
    //     std::cout << iter->second.to_string() << '\n';
    // }
}