#pragma once

#include <iostream>
#include <vector>
#include <string>
#include "Book.h"
#include "Author.h"
#include "Utils\Saver.h"

class Library
{
private:
    int next_book_id = 1;
    int next_author_id = 1;
    
    Saver saver;

    std::vector<Book> books;
    std::vector<Author> authors;
    
    Author* GetAuthor(int id);
    Book* GetBook(int id);

    std::vector<Book> loadBooks();
    std::vector<Author> loadAuthors();

    void saveBook();
    void saveAuthor();

public:
    void viewAll();
    
    void addBook(const std::string &title, const std::string &genre, const int pages, const int author_id);
    void addAuthor(const std::string &name, const std::string &country, const Data &birth);
    
    void editAuthor(int id);
    void editBook(int id);

    void printAuthor(int id);
    void printBook(int id);
    
    void removeAuthor(int id);
    void removeBook(int id);
 
    void sortBooksByYear();
    void saveAll();
    void loadAll();
};
