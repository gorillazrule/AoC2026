#include <iostream>
#include <fstream>
#include <map>
#include <deque>
#include <cassert>
#include <ranges>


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

    std::deque<std::pair<int, int> > max = {
        std::pair<int, int>(-1, -1), std::pair<int, int>(-1, -1), std::pair<int, int>(-1, -1)
    };

    //Go through all the <ID, count> pairs
    for (auto &ID: IDs)
    {
        //if number of occurrences is less than the 3rd max, simply skip to next element
        if (ID.second < max.back().second)
        {
            continue;
        }

        //else find the first max less than the current ID's count, insert the pair before it, and then pop to ensure we are only tracking 3 maxes.
        for (auto it = max.begin(); it != max.end(); ++it)
        {
            if (ID.second > it->second)
            {
                max.insert(it, ID);
                max.pop_back();
                break;
            }
        }
        //sanity check
        assert(max.size() == 3);
    }

    long long product = 1;
    for (auto val: max | std::views::keys)
    {
        std::cout << val << std::endl;
        product *= val;
    }

    std::cout << product << std::endl;

    return 0;
}