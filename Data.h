#pragma once

#include <iostream>

struct Data
{
    int day;
    int month;
    int year;

    friend std::ostream& operator<<(std::ostream &os, Data &data);

    Data();
    Data(int d, int m, int y);
};
