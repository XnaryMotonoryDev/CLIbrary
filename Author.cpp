#include "Author.h"

Author::Author()
{
}

Author::Author(const std::string &name, const std::string &country, const Data &birth)
{
    this->name = name;
    this->country = country;
    birth_data = birth;
}
