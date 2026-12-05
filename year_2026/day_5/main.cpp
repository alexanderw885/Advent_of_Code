#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <unordered_set>

int pressA(int input, int a)
{
    return (input * 10) + a;
}

int timesA(int input, int a)
{
    return input * a;
}

int divideA(int input, int a)
{
    return input / a;
}

int aToB(int input, char a, char b)
{
    std::string text = std::to_string(input);
    for(int i = 0; i < text.size(); i++)
    {
        if(text[i] == a)
        {
            text[i] = b;
        }
    }
    return std::stoi(text);
}

int oct(int input)
{
    int output = 0;
    int i = 0;
    while(input > 0)
    {
        int quotient = input / 8;
        int remainder = input % 8;
        output += remainder * std::pow(10, i++);
        input = quotient;
    }
    return output + input;
}

int bksp(int input)
{
    return input / 10;
}

int main()
{

    std::unordered_set<int> reachable{0};
    const int max_presses = 3000; // Change to 3 for part 1
    int more_added = 1;

    for(int i = 0; i < max_presses && more_added; i++)
    {
        std::unordered_set<int> new_vals;
        for(int n : reachable)
        {
            new_vals.emplace(timesA(n, 9));
            new_vals.emplace(aToB(n, '0', '5'));
            new_vals.emplace(aToB(n, '1', '9'));
            new_vals.emplace(timesA(n, 6));
            new_vals.emplace(pressA(n, 9));
            new_vals.emplace(divideA(n, 2));
            new_vals.emplace(pressA(n, 6));
            new_vals.emplace(oct(n));
            new_vals.emplace(bksp(n));

            // new_vals.emplace(pressA(n, 9));
            // new_vals.emplace(timesA(n, 9));
            // new_vals.emplace(divideA(n, 2));
            // new_vals.emplace(aToB(n, '1', '9'));
            // new_vals.emplace(oct(n));
            // new_vals.emplace(bksp(n));
        }
        int old_size = reachable.size();
        for(int n : new_vals)
        {
            if (n >= 10000)
                continue;
                
            reachable.emplace(n);
        }
        more_added = (old_size < reachable.size());
    }

    int sum = 0;
    for(int n : reachable)
    {
        sum += n;
    }
    std::cout << sum << "\n";
}