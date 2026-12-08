#include <vector>
#include <algorithm>

class Light
{
public:
    int id;
    std::vector<int> connected;
    int row;
    int col;

    Light()
    {
        Light(-1, {});
    }

    Light(int id, std::vector<int> connected)
    {
        this->id = id;
        this->connected = std::vector<int>(connected);
        this->row = -1;
        this->col = -1;
    }

    std::string get_position()
    {
        std::string out = "Invalid position?";
        switch(this->connected.size())
        {
            case 2: out = "corner"; break; 
            case 3: out = "side";  break;
            case 4: out = "inside"; 
        }
        return out;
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

    void set_coords(int row, int col)
    {
        this->row = row;
        this-> col = col;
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

    std::string coord_str()
    {
        return std::to_string(this->row) + ", " + std::to_string(this->col);
    }
};