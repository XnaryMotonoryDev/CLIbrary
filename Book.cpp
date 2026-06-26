#include "Book.h"

Book::Book()
{
}

Book::Book(const int id, const std::string &title, const std::string &genre, const int pages, const int author_id)
{
    this->id = id;
    this->title = title;
    this->genre = genre;
    this->pages = pages;
    this->author_id = author_id;
}