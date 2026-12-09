#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "location.h"

const std::string file = "examples/ex2.txt";
// const std::string file = "input.txt";

std::vector<int> find(std::string id, std::unordered_map<std::string, Location>& locations, std::unordered_set<std::string>& visited)
{
    // std::cout << "looking at " << id << '\n';

    visited.insert(id);
    if(locations.find(id) == locations.end())
    {
        // std::cout << " not in locations list\n";
        return {-1, -1};
    }
    Location loc = locations.at(id);
    if(loc.found)
    {
        // std::cout << "  location " << id <<" has known coords";
        // std::cout << "  " << loc.coords[0] << ',' << loc.coords[1] <<'\n';
        return {loc.coords[0], loc.coords[1]};
    }

    for(Rule r : loc.rules)
    {
        // std::cout << "  looking at " << r.type << " rule\n";
        if(r.type == "relative" && locations.find(r.relative_to[0]) != locations.end())
        {
            std::vector<int> r_coords = find(r.relative_to[0], locations, visited);
            // std::cout << "  " << id << " has recieved the coords\n";
            locations.at(id).coords[0] = r_coords[0] + r.offset[0];
            locations.at(id).coords[1] = r_coords[1] + r.offset[1];
            locations.at(id).found = 1;
            
            return {loc.coords[0], loc.coords[1]};
        }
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
        std::stringstream stream(line);
        std::string token;
        getline(stream, token, ' ');
        if(locations.find(token) == locations.end())
        {
            Location l(line);
            locations.insert({l.name, l});
            continue;
        }
    }
    std::unordered_set<std::string> visited{};
    std::vector<int> output1 = find("SHOVEL", locations, visited);
    std::cout << "Part 1: " << output1[0] << ',' << output1[1] << '\n';

    // std::unordered_set<std::string> visitedP2{};
    // std::vector<int> output2 = find("X", locations, visitedP2);
    // std::cout << "Part 2: " << output2[0] << ',' << output2[1] << '\n';



    for(auto iter = locations.begin(); iter != locations.end(); ++iter)
    {
        std::cout << iter->second.to_string() << '\n';
    }
}