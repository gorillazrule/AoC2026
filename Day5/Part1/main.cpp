#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cassert>
#include <queue>
#include <vector>
#include <set>

int calc(int num, const std::string &operation);
void increment(std::vector<int> &indices, int max);
int process(const std::vector<std::string>& input);
void permutations(const std::vector<std::string> &buttons, std::set<int> &values);
void process_input(std::ifstream &in, std::vector<std::string> &buttons);
int sum(const std::set<int>& values);


int main()
{
    std::vector<std::string> buttons;
    std::set<int> values;
    std::ifstream infile;

    //Test case
    infile.open("./Day5/Input/test.txt");
    process_input(infile,buttons);
    permutations(buttons,values);
    assert(values.size() == 22);
    std::set<int> check {0, 1, 2, 4, 5, 8, 9, 11, 13, 36, 40, 49, 81, 89, 99, 119, 121, 143, 729, 819, 891, 999};
    assert(values == check);
    assert(sum(values) == 4268);

    //Input
    infile.close();
    buttons.clear();
    values.clear();
    infile.open("./Day5/Input/input.txt");
    process_input(infile, buttons);
    permutations(buttons,values);
    std::cout << sum(values) << std::endl;

    return 0;
}

//Perform the given operation on num and return the result
int calc(const int num, const std::string &operation)
{
    //The only operations with a string length of 1 is [A]
    if (operation.length() == 1 )
    {
        return (num * (10 * static_cast<int>(operation.length()))) + stoi(operation);
    }

    //Divide by 10 to lose the least significant digit
    if (operation == "bksp")
    {
        return num / 10;
    }

    //Use std::oct to parse the number as a string and convert back to int after
    if (operation == "oct")
    {
        std::stringstream ss;
        ss << std::oct << num;
        std::string oct;
        ss >> oct;
        return stoi(oct);
    }

    //multiply by 10, to make room for a new digit and then add the value
    if (operation.at(0) == '*')
    {
        return num * std::stoi(operation.substr(1));
    }

    //divide by the value
    if (operation.at(0) == '/')
    {
        return num / std::stoi(operation.substr(1));
    }

    //convert the number to a string, and replace the characters before converting back to int
    //Technically this should be done so that it can handle more than a single digit as A or B, but neither the test case nor input have anything with A,B > 9
    if (operation.substr(1,2) == "->")
    {
        const char a = operation.at(0);
        const char b = operation.at(3);
        std::string n = std::to_string(num);
        std::ranges::replace(n, a, b);
        return stoi(n);
    }

    std::cout << "Unrecognized operation: " << operation << std::endl;
    return -1;
}

//Increment the indices in the vector, ensuring that it carries when necessary
void increment(std::vector<int> &indices, const int max)
{
    //increment the least significant digit
    auto it = indices.rbegin();
    ++*it;
    //Carry the digit if necessary
    while (it + 1 != indices.rend() && *it >= max)
    {
        *it = 0;
        ++it;
        ++*it;
    }
}

//Process a vector of button presses and return the result
int process(const std::vector<std::string>& input)
{
    int display = 0;
    for (const std::string& command : input)
    {
        display = calc(display, command);
    }

    return display;
}

//Modify values to contain the results of all permutations of button presses up to a length of 3
void permutations(const std::vector<std::string> &buttons, std::set<int> &values)
{
    //Go through permutations of button presses from length 1 to 3
    for (int i = 1; i <= 3; ++i)
    {
        std::vector<int> indices (i,0);
        std::vector<std::string> input;
        while (indices.at(0) < buttons.size())
        {
            input.clear();
            for (int index : indices)
            {
                input.push_back(buttons.at(index));
            }
            values.insert(process(input));
            increment(indices, static_cast<int>(buttons.size()));
        }
    }
}

//Modify buttons to contain the list of all buttons based on the input file
void process_input(std::ifstream &in, std::vector<std::string> &buttons)
{
    std::string operation;
    while (in >> operation)
    {
        //take substring of operation, cutting of the [ ] around it.
        operation = operation.substr(1,operation.size() - 2);
        buttons.push_back(operation);
    }
}

//Returns the Sum of all values in a set
int sum(const std::set<int>& values)
{
    int s = 0;
    for (int i : values)
    {
        s += i;
    }

    return s;
}