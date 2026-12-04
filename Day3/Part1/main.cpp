#include <iostream>
#include <Matrix.h>
#include <cassert>

bool interpret(char c);
int squareChecker(Matrix<bool>& map);

int main()
{
    std::ifstream infile;
    //testcases
    for (int i = 1; i < 11; ++i)
    {
        infile.open("./Day3/Input/test" + std::to_string(i) + ".txt");

        Matrix<bool> map(infile, interpret);
        int count = squareChecker(map);

        switch (i)
        {
            case 1:
            case 2:
            case 3:
            case 4:
                assert(count == 1);
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                assert(count == 2);
                break;
            case 9:
                assert(count == 5);
                break;
            case 10:
                assert(count == 30);
                break;
            default:
                std::cout << "something went wrong!" << std::endl;
                assert(1==2);
        }
        infile.close();
    }

    infile.open("./Day3/Input/input.txt");
    Matrix<bool> map(infile, interpret);
    int count = squareChecker(map);

    std::cout << count << std::endl;


    return 0;
}

//Turn char into boolean based on whether there is a tree present or not.
bool interpret(const char c)
{
    if (c == '#')
    {
        return true;
    }

    if (c == '.')
    {
        return false;
    }

    std::cout << "Unexpected character: " << c << std::endl;
    return false;
}

//Check for all possible squares
int squareChecker(Matrix<bool>& map)
{
    int squares = 0;
    //iterate over entire matrix, leaving off the bottom and right edges because a square needs at least side length of 2.
    for (int j = 0; j < map.getHeight() - 1; ++j)
    {
        for (int i = 0; i < map.getWidth() - 1; ++i)
        {
            //if there isn't a tree at this position, move on
            if (map.get(i,j) != true)
            {
                continue;
            }
            //determine the maximum size of square based on room left to each edge.
            int width_left = map.getWidth() - i;
            int height_left = map.getHeight() - j;
            int min = (width_left < height_left) ? width_left : height_left;
            //check for every possible size of square with current position as the upper left vertex.
            for (int k = 1; k < min; ++k)
            {
                if (map.get(i+k, j) && map.get(i, j+k) && map.get(i+k, j+k))
                {
                    ++squares;
                }
            }
        }
    }

    return squares;
}