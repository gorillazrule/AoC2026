#include <iostream>
#include <fstream>
#include <cassert>

long long calc_distance(const std::string &input);


int main()
{

    //test cases
    assert(calc_distance("test4.txt") == 32);
    assert(calc_distance("test5.txt") == 33);
    assert(calc_distance("test6.txt") == 55);
    assert(calc_distance("test7.txt") == 103);

    std::cout << calc_distance("input.txt") << std::endl;

    return 0;
}

long long calc_distance(const std::string &input)
{

    std::ifstream infile("./Day2/Input/" + input);

    std::string instructions;
    getline(infile,instructions);

    long long dist = 0;

    //create an array to count the occurrences of each checkpoint
    int instructionCount[6] = {0,0,0,0,0,0};
    //loop through each character and increment the appropriate index of the array
    for (const auto ch: instructions)
    {
        int next;
        switch (ch)
        {
            case 'r':
                ++instructionCount[0];
                break;
            case 'o':
                ++instructionCount[1];
                break;
            case 'y':
                ++instructionCount[2];
                break;
            case 'g':
                ++instructionCount[3];
                break;
            case 'b':
                ++instructionCount[4];
                break;
            case 'v':
                ++instructionCount[5];
                break;
            default:
                std::cout << "Error! Unexpected character: " << ch << std::endl;
                return -1;
        }
    }

    //increment distance based on the number of r waypoints
    dist += (6 * instructionCount[0]);

    int cur = 0;
    //loop through the rest of the array
    for (int i = 5; i >= 1; --i)
    {
        //if there is a waypoint missing, move on
        if (instructionCount[i] == 0)
        {
            continue;
        }

        //add the distance from the previous waypoint
        if (cur == 0)
        {
            dist += (i - cur);
        }
        else
        {
            dist += ((6 - cur) + i);
        }

        //if more than 1, add the distance based on the remaining number of waypoints of the same type to get to.
        if (instructionCount[i] > 1)
        {
            dist += 6 * (instructionCount[i] - 1);
        }
        cur = i;
    }

    return dist;
}
