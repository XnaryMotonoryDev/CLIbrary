#include "Author.h"

Author::Author()
{
}

Author::Author(const int id, const std::string &name, const std::string &country, const Data &birth)
{
    this->id = id;
    this->name = name;
    this->country = country;
    birth_data = birth;
}
