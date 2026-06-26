#pragma once

#include <iostream>
#include <string>

struct FullName
{
    std::string first_name;
    std::string second_name;
    std::string last_name;

    friend std::ostream& operator<<(std::ostream &os, FullName &name);
};