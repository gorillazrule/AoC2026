#ifndef AOC2026_MATRIX_H
#define AOC2026_MATRIX_H

#include <vector>
#include <fstream>
#include <iostream>

template <typename T>
class Matrix
{
private:
    std::vector<T> data;
    int height;
    int width;

public:
    explicit Matrix<T>(std::ifstream &input, T (*interpret)(char));
    explicit Matrix<T>(std::ifstream &input);
    explicit Matrix<T>(int h, int w, T elem);
    void set(int x, int y, T elem);
    void set(const std::pair<int,int> &coord, T elem);
    [[nodiscard]] T get(int x, int y);
    [[nodiscard]] T get(const std::pair<int,int> &coord);
    void print();
    [[nodiscard]] int getHeight() const;
    [[nodiscard]] int getWidth() const;
    [[nodiscard]] bool inBounds(int x, int y) const;
    [[nodiscard]] bool inBounds(const std::pair<int,int> &coord) const;

};

template<typename T>
Matrix<T>::Matrix(std::ifstream &input, T (*interpret)(char))
{
    std::string line;
    width = 0;
    height = 0;

    while (getline(input,line))
    {
        if (width == 0)
        {
            width = static_cast<int>(line.size());
        }

        for (char c : line)
        {
            data.push_back(interpret(c));
        }

        ++height;
    }

}

template<typename T>
Matrix<T>::Matrix(std::ifstream &input) : Matrix(input, [](char c) {return c;}) {}

template<typename T>
Matrix<T>::Matrix(const int h, const int w, T elem)
{
    height = h;
    width = w;
    data.resize(w*h);

    std::fill(data.begin(),data.end(), elem);
}

template<typename T>
void Matrix<T>::set(const int x, const int y, T elem)
{
    data.at(y * width + x) = elem;
}

template<typename T>
void Matrix<T>::set(const std::pair<int, int> &coord, T elem)
{
    this->set(coord.first, coord.second, elem);
}

template<typename T>
T Matrix<T>::get(const int x, const int y)
{
    return data.at((y * width) + x);
}

template<typename T>
T Matrix<T>::get(const std::pair<int, int> &coord)
{
    return this->get(coord.first, coord.second);
}

template<typename T>
void Matrix<T>::print()
{
    for (int j = 0; j < height; ++j)
    {
        for (int i = 0; i < width; ++i)
        {
            std::cout << this->get(i,j);
        }
        std::cout << std::endl;
    }
    std::cout << std::endl << std::endl;
}

template<typename T>
int Matrix<T>::getHeight() const
{
    return height;
}

template<typename T>
int Matrix<T>::getWidth() const
{
    return width;
}

template<typename T>
bool Matrix<T>::inBounds(const int x, const int y) const
{
    if ( x < 0 || x >= width)
    {
        return false;
    }
    if (y < 0 || y >= height)
    {
        return false;
    }
    return true;
}

template<typename T>
bool Matrix<T>::inBounds(const std::pair<int, int> &coord) const
{
    return this->inBounds(coord.first,coord.second);
}


#endif //AOC2026_MATRIX_H
