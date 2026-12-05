#include <cassert>
#include <cmath>
#include <iostream>
#include <fstream>

int min_operations(const std::string& code);
bool equivalent(const std::string &code, std::string instr);

int main()
{
    std::ifstream infile;

    //Test cases
    for (int i = 1; i < 9; ++i)
    {
        infile.open("./Day4/Input/test" + std::to_string(i) + ".txt");
        std::string line;
        long long instructions = 0;
        while (getline(infile,line))
        {
            instructions += min_operations(line);
        }

        switch (i)
        {
            case 1:
                assert(instructions == 3);
                break;
            case 2:
                assert(instructions == 2);
                break;
            case 3:
            case 8:
                assert(instructions == 5);
                break;
            case 4:
                assert(instructions == 4);
                break;
            case 5:
            case 6:
                assert(instructions == 1);
                break;
            case 7:
                assert(instructions == 16);
                break;
            default:
                std::cout << "Something went wrong!" << std::endl;
                assert(1 == 2);
        }

        infile.close();
    }

    infile.open("./Day4/Input/input.txt");
    std::string line;
    long long instructions = 0;
    while (getline(infile, line))
    {
        instructions += min_operations(line);
    }

    std::cout << instructions << std::endl;


    return 0;
}

int min_operations(const std::string& code)
{
    //start with character 1, and find the first substring that can be used to create the barcode
    for (int i = 1; i < code.length(); ++ i)
    {
        //take he first i characters of the code and repeat them until you get a character of length >= code
        std::string instr = code.substr(0,i);

        if (equivalent(code,instr))
        {
            return i;
        }
    }

    return static_cast<int>(code.length());
}


//Check whether the instruction can be used to get the barcode.
bool equivalent(const std::string &code, std::string instr)
{
    //Check the substring repeatedly against the full code.
    for (int i = 0; i < ceil(static_cast<double>((code.length())) / static_cast<double>(instr.length())); ++ i)
    {
        for (int j = 0; j < instr.length(); ++j)
        {
            //get the offset of the instructions into the code
            const int offset = i * static_cast<int>(instr.length()) + j;
            //if the instruction doesn't divide evenly into the code and has extra
            if (offset >= code.length())
            {
                break;
            }
            const char lhs = code.at(offset);
            const char rhs = instr.at(j);
            if (lhs != rhs)
            {
                //if the instruction isn't a wildcard, the 2 patterns don't match.
                if (rhs != '?' && lhs != '?')
                {
                    return false;
                }

                //Replace the wildcard with the first character it is forced to be
                if (rhs == '?' && (lhs != '?'))
                {
                    instr.at(j) = lhs;
                }
            }
        }
    }

    return true;
}
