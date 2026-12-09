#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>

struct Rule
{
    std::string type;
    int offset[2];
    std::vector<std::string> relative_to;
};

class Location
{
public:
    std::string name;
    int found;
    int coords[2];
    std::vector<Rule> rules;

    Location(std::string line)
    {
        std::stringstream stream(line);
        std::string token;
        getline(stream, token, ' ');
        this->name = token;
        getline(stream, token, ' ');
        getline(stream, token, ' ');

        if(token == "at")
        {
            this->found = 1;
            getline(stream, token, ',');
            coords[0] = std::stoi(token);
            getline(stream, token);
            coords[1] = std::stoi(token);
        }
        else if (token[0] == '+' or token[0] == '-')
        {
            this->found = 0;
            Rule r;
            r.type = "relative";

            std::stringstream coords(token);
            std::string place;
            getline(coords, place, ',');
            r.offset[0] = std::stoi(place);
            getline(coords, place);
            r.offset[1] = std::stoi(place);

            getline(stream, token, ' ');
            getline(stream, token, ' ');
            r.relative_to.push_back(token);
            this->rules.push_back(r);
        }
        else 
        {
            this->found = 0;
            Rule r;
            r.type = "between";

            getline(stream, token, ' ');
            r.relative_to.push_back(token);
            getline(stream, token, ' ');
            getline(stream, token, ' ');
            r.relative_to.push_back(token);
            this->rules.push_back(r);
        }
    }

    // std::vector<int> get_coords(std::unordered_map<std::string, Location>& locations)
    // {
    //     std::cout << "Getting coords of " << this->name << "\n";
    //     if(this->type == "found")
    //     {
    //         return {this->coords[0], this->coords[1]};
    //     }
    //     if(this->type == "relative")
    //     {
    //         std::vector<int> relative_coords = locations.at(this->relative_to[0]).get_coords(locations);
    //         this->coords[0] = relative_coords[0] + this->offset[0];
    //         this->coords[1] = relative_coords[1] + this->offset[1];
    //         this->type = "found";
    //         return {this->coords[0], this->coords[1]};
    //     }

    //     if(this->type == "between")
    //     {
    //         std::vector<int> relative0 = locations.at(this->relative_to[0]).get_coords(locations);
    //         std::vector<int> relative1 = locations.at(this->relative_to[1]).get_coords(locations);
    //         this->coords[0] = (relative0[0] + relative1[0]) / 2;
    //         this->coords[1] = (relative0[1] + relative1[1]) / 2;
    //         this->type = "found";
    //         return {this->coords[0], this->coords[1]};
    //     }
    //     return {0,0};
    // }

    std::string to_string()
    {
        std::string out = this->name + ": ";
        if(this->found)
        {
            out += "found at " + std::to_string(this->coords[0]) + ", " + std::to_string(this->coords[1]);
        }
        // else if(this->type == "relative")
        // {
        //     out += "offset from " + this->relative_to[0] + " by ";
        //     out += std::to_string(this->offset[0]) + ", ";
        //     out += std::to_string(this->offset[1]);
        // }
        // else
        // {
        //     out += "between " + this->relative_to[0] + " and ";
        //     out += this->relative_to[1];
        // }
        return out;
    }
};