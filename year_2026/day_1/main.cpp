#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

const string file = "input.txt";

int main()
{
    ifstream input(file);
    map<int, int> map;

    // Read file into map
    string line;
    while (getline(input, line))
    {
        int id = stoi(line);
        if (map.find(id) == map.end())
        {
            map[id] = 0;
        }
        map[id]++;
    }
    
    // convert map into array for sorting
    vector<pair<int, int>> vec;
    for(auto it = map.begin(); it != map.end(); ++it)
    {
        vec.push_back(pair(it->first, it->second));
    }

    // sort
    std::sort(vec.begin(), vec.end(), [](pair<int, int> left, pair<int, int> right) {
        return right.second < left.second;
    });

    // Get answers
    int most = 1;
    int least = 1;
    for(int i = 0; i < 3; i++)
    {
        most *= vec[i].first;
        least *= vec[vec.size() - 1 - i].first;
    }
    cout << "Part 1: " << most << std::endl;
    cout << "Part 2: " << least << std::endl;
}
