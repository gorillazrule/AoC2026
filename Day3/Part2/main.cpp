#include <iostream>
#include <Matrix.h>
#include <cassert>

bool interpret(char c);
int squareChecker(Matrix<bool>& map);

int main()
{
    std::ifstream infile;
    //testcases
    for (int i = 1; i < 9; ++i)
    {
        infile.open("./Day3/Input/test" + std::to_string(i) + "b.txt");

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
                assert(count == 6);
                break;
            case 7:
                assert(count == 5);
                break;
            case 8:
                assert(count == 196);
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
            //minimum trick no longer works because a square could theoretically be out of bounds in grid aligned mode, but rotate into bounds.
            //i.e testcase 2b
            //probably overkill to get the maximum size every single time, but don't have the patience to determine the appropriate cut-off
            int width = map.getWidth();
            int height = map.getHeight();
            int max = (width > height) ? width : height;

            //check for every possible size of square with current position as the upper left vertex.
            //Check for all possible rotations of square, staring with grid aligned. Keep the upper left vertex in place through rotations.
            for (int k = 1; k < max; ++k)
            {
                int deltaX = 0;
                int deltaY = 0;
                while (deltaY < k)
                {
                    std::pair<int, int> v2;
                    std::pair<int,int> v3;
                    std::pair<int,int> v4;

                    //calculate where the other 3 vertices should be.
                    v2.first = i + k - deltaX;
                    v2.second = j + deltaY;

                    v3.first = i + k - (2 * deltaX);
                    v3.second = j + k;

                    v4.first = i - deltaX;
                    v4.second = j + k - deltaY;

                    //verify all 3 new vertices are within the bounds of the map
                    if (!map.inBounds(v2) || !map.inBounds(v3) || !map.inBounds(v4))
                    {
                        ++deltaX;
                        ++deltaY;
                        continue;
                    }

                    if (map.get(v2) && map.get(v3) && map.get(v4))
                    {
                        ++squares;
                    }
                    ++deltaX;
                    ++deltaY;
                }

            }
        }
    }

    return squares;
}