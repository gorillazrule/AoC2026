#include <iostream>
#include <fstream>
#include <map>
#include <deque>
#include <cassert>
#include <ranges>
#include <climits>


int main()
{
    std::ifstream infile("./Day1/Input/input.txt");

    std::string line;

    std::map<int, int> IDs;

    //Read inputs into map.
    while (std::getline(infile, line))
    {
        //If the ID already exists in the map, increment the count. Else insert a new element with count 1.
        if (int id = std::stoi(line); IDs.contains(id))
        {
            IDs[id] = IDs[id] + 1;
        } else
        {
            IDs.insert(std::pair<int, int>(id, 1));
        }
    }

    std::deque<std::pair<int, int> > min = {
        std::pair<int, int>(-1, INT_MAX), std::pair<int, int>(-1, INT_MAX), std::pair<int, int>(-1, INT_MAX)
    };

    //Go through all the <ID, count> pairs
    for (auto &ID: IDs)
    {
        //if number of occurrences is less than the 3rd min, simply skip to next element
        if (ID.second > min.back().second)
        {
            continue;
        }

        //else find the first min greater than the current ID's count, insert the pair before it, and then pop to ensure we are only tracking 3 maxes.
        for (auto it = min.begin(); it != min.end(); ++it)
        {
            if (ID.second < it->second)
            {
                min.insert(it, ID);
                min.pop_back();
                break;
            }
        }
        //sanity check
        assert(min.size() == 3);
    }

    long long product = 1;
    for (auto val: min | std::views::keys)
    {
        std::cout << val << std::endl;
        product *= val;
    }

    std::cout << product << std::endl;

    return 0;
}