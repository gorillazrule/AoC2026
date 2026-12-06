#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cassert>
#include <queue>
#include <vector>
#include <set>


int calc(int num, const std::string &operation);
void evaluate(const std::vector<std::string> &buttons, std::set<int> &values);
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
    evaluate(buttons,values);
    const long long s = sum(values);
    std::cout << "Test cases sum: " << s << std::endl;
    assert(s == 35332647);

    //Input
    infile.close();
    buttons.clear();
    values.clear();
    infile.open("./Day5/Input/input.txt");
    process_input(infile, buttons);
    evaluate(buttons,values);
    std::cout << sum(values) << std::endl;

    return 0;
}

//Perform the given operation on num and return the result
int calc(const int num, const std::string &operation)
{
    int result = 0;
    //The only operations with a string length of 1 is [A]
    if (operation.length() == 1 )
    {
        result = (num * (10 * static_cast<int>(operation.length()))) + stoi(operation);
    }

    //Divide by 10 to lose the least significant digit
    else if (operation == "bksp")
    {
        result = num / 10;
    }

    //Use std::oct to parse the number as a string and convert back to int after
    else if (operation == "oct")
    {
        std::stringstream ss;
        ss << std::oct << num;
        std::string oct;
        ss >> oct;
        result = stoi(oct);
    }

    //multiply by 10, to make room for a new digit and then add the value
    else if (operation.at(0) == '*')
    {
        result = num * std::stoi(operation.substr(1));
    }

    //divide by the value
    else if (operation.at(0) == '/')
    {
        result = num / std::stoi(operation.substr(1));
    }

    //convert the number to a string, and replace the characters before converting back to int
    //Technically this should be done so that it can handle more than a single digit as A or B, but neither the test case nor input have anything with A,B > 9
    else if (operation.substr(1,2) == "->")
    {
        const char a = operation.at(0);
        const char b = operation.at(3);
        std::string n = std::to_string(num);
        std::ranges::replace(n, a, b);
        result = stoi(n);
    }
    else
    {
        std::cout << "Unrecognized operation: " << operation << std::endl;
        return -1;
    }

    //if the result would be >4 digits, return the original number. Otherwise return the result of the operation.
    if (result >= 10000)
    {
        return num;
    }

    return result;

}

//evaluate all possible numbers from button presses.
void evaluate(const std::vector<std::string> &buttons, std::set<int> &values)
{
    std::queue<int> numbers;
    numbers.push(0);


    while (!numbers.empty())
    {
        for (const std::string& op : buttons)
        {
            //calculate the result of performing each button press on the number at the front of the queue.
            int res = calc(numbers.front(),op);
            //if it results in a new number, add that number to the queue
            const auto result = values.insert(res);
            if (result.second)
            {
                numbers.push(res);
            }
        }
        numbers.pop();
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