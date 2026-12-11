#include <cassert>
#include <cmath>
#include <iostream>
#include <fstream>
#include <Matrix.h>
#include <map>
#include <set>
#include <sstream>

std::map<int,std::set<int>> read_input(std::ifstream &in);
void place(std::map<int,std::set<int>> &map, Matrix<int> &grid);
void corner(std::map<int,std::set<int>> &map, Matrix<int> &grid);
bool edge(std::map<int,std::set<int>> &map, Matrix<int> &grid, int pos1, int  pos2);
void diagonal(std::map<int,std::set<int>> &map, Matrix<int> &grid, int pos1, int pos2);

int main()
{
    std::ifstream infile;
    std::map<int,std::set<int>> map;

    //Test case
    infile.open("./Day6/Input/test.txt");
    map = read_input(infile);
    int side = static_cast<int>(std::sqrt(map.size()));
    Matrix<int> grid(side,side, 0);
    place(map,grid);
    int center = grid.get(grid.getWidth()/ 2, grid.getHeight() / 2);
    assert(center == 6);


    //input
    infile.close();
    infile.open("./Day6/Input/input.txt");
    map = read_input(infile);
    side = static_cast<int>(std::sqrt(map.size()));
    grid = Matrix<int>(side,side,0);
    place(map,grid);
    center = grid.get(grid.getWidth() / 2, grid.getHeight() / 2);

    std::cout << center << std::endl;

    return 0;
}

//Process the input and return a map with lights and all their connections.
std::map<int,std::set<int>> read_input(std::ifstream &in)
{
    std::string line;
    std::map<int,std::set<int>> map;
    while (getline(in, line))
    {
        //Put the line into a stringstream to easily red it in by delimiters.
        std::stringstream ss;
        ss << line;
        std::string strId;
        getline(ss,strId,'-');
        int id = stoi(strId);

        std::set<int> connections;
        while (getline(ss,strId,','))
        {
            int conId = stoi(strId);
            connections.insert(conId);
            //Make the connection reflexive
            if (map.contains(conId))
            {
                map.at(conId).insert(id);
            }
            else
            {
                std::set<int> reflex;
                reflex.insert(id);
                map.emplace(conId,reflex);
            }
        }
        if (map.contains(id))
        {
            map.at(id).insert(connections.begin(),connections.end());
        }
        else
        {
            map.emplace(id,connections);
        }

    }

    return map;
}

void place(std::map<int,std::set<int>> &map, Matrix<int> &grid)
{
    corner(map,grid);
    int x = 0;
    int y = 0;
    //Alternate between placing edges, and filling in the diagonal.
    while (!edge(map,grid,x,y))
    {
        ++x;
        ++y;
        diagonal(map,grid,x,0);
    }
    //Finish filling in the diagonal for the rest of the grid
    ++x;
    y = 0;
    while (!map.empty())
    {
        diagonal(map,grid,x, y);
        ++y;
    }
}

//Place the first corner encountered into the grid.
void corner(std::map<int,std::set<int>> &map, Matrix<int> &grid)
{
    auto it = map.begin();
    while (it->second.size() != 2)
    {
        ++it;
    }

    grid.set(0,0,it->first);
    map.erase(it);
}

//Place the next lights along the edge of the grid. Returns true if the lights placed were corners
bool edge(std::map<int,std::set<int>> &map, Matrix<int> &grid, const int pos1, const int  pos2)
{
    //Find the light that each edge connects to.
    const int topEdge = grid.get(pos1,0);
    const int leftEdge = grid.get(0,pos2);
    bool topFound = false;
    bool leftFound = false;
    auto it = map.begin();
    std::vector<int> marked;
    bool cornerPlaced = false;

    //Loop through the map of lights and find the one that connects to each edge. There should only be 1 possibility
    while (!topFound || !leftFound)
    {
        //Safety check. Should not be triggered. If it is, stop immediately
        if (it == map.end())
        {
            if (!topFound)
            {
                std::cout << "No edge found connecting to " << topEdge << std::endl;
            }
            if (!leftFound)
            {
                std::cout << "No edge found connecting to " << leftEdge << std::endl;
            }
            assert(1 == 2);
        }

        if (!topFound && it->second.size() < 4 && it->second.contains(topEdge))
        {
            grid.set(pos1 + 1, 0, it->first);
            marked.push_back(it->first);
            topFound = true;
            if (it->second.size() == 2)
            {
                cornerPlaced = true;
            }
        }
        else if (!leftFound && it->second.size() < 4 && it->second.contains(leftEdge))
        {
            grid.set(0, pos2 + 1, it->first);
            marked.push_back(it->first);
            leftFound = true;
            if (it->second.size() == 2)
            {
                cornerPlaced = true;
            }
        }

        ++it;
    }

    //Remove the placed lights from the map
    for (int i : marked)
    {
        map.erase(i);
    }

    return cornerPlaced;
}

//Place the lights along the diagonal, based on the 2 known neighboring lights
void diagonal(std::map<int,std::set<int>> &map, Matrix<int> &grid, const int pos1, const int pos2)
{
    std::pair<int,int> coord = {pos1, pos2 + 1};
    std::vector<int> marked;

    while (coord.first > pos2)
    {
        //Get the 2 known neighbors
        int north = grid.get(coord.first, coord.second - 1);
        int east = grid.get(coord.first - 1, coord.second);

        for (const auto& light : map)
        {
            if (light.second.contains(north) && light.second.contains(east))
            {
                grid.set(coord,light.first);
                marked.push_back(light.first);
                break;
            }
        }

        --coord.first;
        ++coord.second;
    }

    //Remove the placed lights from the map
    for (int i : marked)
    {
        map.erase(i);
    }
}