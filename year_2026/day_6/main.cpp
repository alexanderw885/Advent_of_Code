#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <unordered_map>

#include "light.h"

const std::string file = "examples/ex1.txt";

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
    for(auto iter = lights.begin(); iter != lights.end(); ++iter)
    {
        Light l = iter->second;
        if(l.get_position() == "corner")
        {
            corner = iter->second;
            break;
        }
    }

    std::cout << "Corner: " << corner.to_string() << "\n\n";

    for(auto iter = lights.begin(); iter != lights.end(); ++iter)
    {
        std::cout << iter->second.to_string() << "\n";
    }
}