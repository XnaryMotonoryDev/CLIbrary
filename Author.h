#pragma once

#include <iostream>
#include <string>
#include "Data.h"

struct Author
{
    std::string country;
    std::string name;
    int id;

    Data birth_data;

    Author();
    Author(const std::string &name, const std::string &country, const Data &birth);
};
