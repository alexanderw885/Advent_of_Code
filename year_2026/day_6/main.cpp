#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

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
    std::vector<Light> lights;
    while(getline(input, line))
    {
        Light l = parse_line(line);
        lights.push_back(l);
    }
    std::sort(lights.begin(), lights.end(), [](Light l, Light r)
    {
        return l.id < r.id;
    });

    // Populate array with missing lights
    for(int i = 0; i < lights.size(); i++)
    {
        if(lights[i].id != i)
            lights.insert(lights.begin()+i, Light(i, std::vector<int>{}));
    }

    // Add missing connections to each light
    for(int i = 1; i < lights.size(); i++)
    {
        for(int id : lights[i].connected)
            lights[id].add_connection(i);
    }

    for(int i = 1; i < lights.size(); i++)
    {
        std::cout << lights[i].to_string() << "\n";
    }
    
}