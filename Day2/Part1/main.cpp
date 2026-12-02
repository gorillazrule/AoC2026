#include <iostream>
#include <fstream>
#include <cassert>

long long calc_distance(const std::string &input);

int main()
{
    //Try the test cases to make sure the program is working as expected before running it on the real input.
    assert(calc_distance("test1.txt") == 11);
    assert(calc_distance("test2.txt") == 30);
    assert(calc_distance("test3.txt") == 35);

    std::cout << calc_distance("input.txt") << std::endl;

    return 0;
}

long long calc_distance(const std::string &input)
{
    std::ifstream infile("./Day2/Input/" + input);

    std::string instructions;
    getline(infile,instructions);

    //The starting point is 'r' or 0 in this system
    int cur = 0;
    long long dist = 0;

    //loop through each character and associate the letter with a number
    for (const auto ch: instructions)
    {
        int next;
        switch (ch)
        {
            case 'r':
                next = 0;
                break;
            case 'o':
                next = 1;
                break;
            case 'y':
                next = 2;
                break;
            case 'g':
                next = 3;
                break;
            case 'b':
                next = 4;
                break;
            case 'v':
                next = 5;
                break;
            default:
                std::cout << "Error! Unexpected character: " << ch << std::endl;
                return -1;
        }

        //the cycle of waypoints repeats every 6 characters, so if the next waypoint is the same as the current 1, it is 6 away
        if (next == cur)
        {
            dist += 6;
        }
        //if the waypoint is forward in the same cycle
        else if (next > cur)
        {
            dist += (next - cur);
        }
        //if the next waypoint doesn't occur till the next cycle.
        else
        {
            dist += ((6-cur) + next);
        }

        cur = next;
    }

   return dist;
}