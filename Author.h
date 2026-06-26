#pragma once

#include <iostream>
#include <string>
#include "Data.h"

struct Author
{
    int id;
    std::string country;
    std::string name;

    Data birth_data;

    Author();
    Author(const int id, const std::string &name, const std::string &country, const Data &birth);
};
