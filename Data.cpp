#include "Data.h"

std::ostream &operator<<(std::ostream &os, Data &data)
{
    os<<data.day<<':'<<data.month<<':'<<data.year;
    return os;
}

Data::Data()
{
}

Data::Data(int d, int m, int y)
{
    day = d;
    month = m;
    year = y;
}
