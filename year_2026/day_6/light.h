#include <vector>
#include <algorithm>

class Light
{
public:
    int id;
    std::vector<int> connected;
    int row;
    int col;
    std::string position;

    Light(int id, std::vector<int> connected)
    {
        this->id = id;
        this->connected = std::vector<int>(connected);
        this->row = -1;
        this->col = -1;
        switch(this->connected.size())
        {
            case 2: position = "corner"; 
            case 3: position = "side"; 
            case 4: position = "inside"; 
        }
    }

    void add_connection(int id)
    {
        if(std::find(this->connected.begin(), 
                    this->connected.end(), 
                    id) == this->connected.end())
        {
            this->connected.push_back(id);
        }
    }

    std::string to_string()
    {
        std::string out = std::to_string(this->id) + " : ";
        for(int id : this->connected)
        {
            out += std::to_string(id) + ", ";
        }
        return out;
    }
};