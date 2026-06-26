#include "FullName.h"

std::ostream &operator<<(std::ostream &os, FullName &name)
{
    os<<name.first_name<<' '<<name.second_name<<' '<<name.last_name;
    return os;
}