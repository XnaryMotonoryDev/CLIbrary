#pragma once

#include <iostream>
#include <string>
#include "Data.h"

struct Book
{
    std::string title;
    std::string genre;
    int pages;
    int id;
    int author_id;

    Data publication_year;

    Book();
    Book(const int id, 
        const std::string &title, 
        const std::string &genre, 
        const int pages, 
        const int author_id);
};
