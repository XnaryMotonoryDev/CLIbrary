#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include "string.h"
#include "Library.h"

using namespace std;

void Library::viewAll()
{
    if (books.empty())
    {
        cout<<"\tТут пусто";
        return;
    }

    cout<<"\t\tКниги:\n";
    for (auto& book : books)
    {
        cout<<'\t'<<"ID "<<book.id
            <<": "<<book.title
            <<", жанр: "<<book.genre
            <<", стр. "<<book.pages
            <<", authon_id: "<<book.author_id<<'\n';
    }

    if (authors.empty())
    {
        cout<<"\tТут пусто";
        return;
    }

    cout<<"\t\tАвторы:\n";
    for (auto& author : authors)
    {
        cout<<'\t'<<"ID "<<author.id
            <<": "<<author.name
            <<", страна: "<<author.country
            <<", дата рождения: "<<author.birth_data<<'\n';
    }
}

void Library::addBook(const string &title, const string &genre, const int pages, const int author_id) {
    Author* a = GetAuthor(author_id);
    if (a)
    {
        Book book = Book(next_book_id++, title, genre, pages, author_id);
        books.push_back(book);
    }
    else
    {
        cout<<"Вы не можете записать книгу указав несуществующего автора\n";
    }
}

void Library::addAuthor(const std::string &name, const std::string &country, const Data &birth)
{
    Author author = Author(next_author_id++, name, country, birth);
    authors.push_back(author);
}

Author *Library::GetAuthor(int id)
{
    for (auto& a : authors)
    {
        if (a.id == id)
            return &a;
    }
    return nullptr;
}

Book *Library::GetBook(int id)
{
    for (auto& b : books)
    {
        if (b.id == id)
            return &b;
    }
    return nullptr;
}

void Library::editAuthor(int id)
{
    Author* a = GetAuthor(id);
    if (!a)
    {
        cout << "\tАвтор с ID " << id << " не найден\n";
        return;
    }
    
    string name, country;
    cout<<"Новое имя (\""<<a->name<<"\"): ";
    cin>>name;
    cout<<"\nНовая страна (\""<<a->country<<"\"): ";
    cin>>country;

    a->name = name;
    a->country = country;

    cout<<"\nИзменения внесены";
}

void Library::editBook(int id)
{
    Book* b = GetBook(id);
    if (!b)
    {
        cout << "\tКнига с ID " << id << " не найден\n";
        return;
    }

    string title;
    cout<<"Новое название (\""<<b->title<<"\"): ";
    cin>>title;

    b->title = title;
    
    cout<<"\nИзменения внесены";
}

void Library::printAuthor(int id)
{
    Author* a = GetAuthor(id);
    if (!a)
    {
        cout << "\tАвтор с ID " << id << " не найден\n";
        return;
    }

    cout << "\tКниги этого автора:\n";
    bool hasBooks = false;
    for (const auto& book : books) {
        if (book.author_id == id) {
            cout << "\t\t- " << book.title
                 << " (" << book.genre
                 << ", " << book.pages << " стр.)\n";
            hasBooks = true;
        }
    }

    if (!hasBooks) {
        cout << "\t\t(У автора пока нет книг)\n";
    }
}

void Library::printBook(int id)
{
    Book* b = GetBook(id);
    if (b)
        cout<<'\t'<<b->title<<'\n';
    else
        cout<<"\tКнига не найдена \n";
}

void Library::removeAuthor(int id)
{
    for (auto it = authors.begin(); it != authors.end(); ++it)
    {
        if (it->id == id)
        {            
            for (auto bit = books.begin(); bit != books.end(); )
            {
                if (bit->author_id == id)
                {
                    cout << "\tКнига \"" << bit->title << "\" удалена\n";
                    bit = books.erase(bit);
                }
                else
                {
                    ++bit;
                }
            }

            cout << "\tАвтор " << it->name << " удалён\n";
            authors.erase(it);
            return;
        }
    }

    cout << "\tАвтор с ID " << id << " не найден\n";
}

void Library::removeBook(int id)
{
    for (auto it = books.begin(); it != books.end(); ++it)
    {
        if (it->id == id)
        {
            cout<<"\tКнига: "<<it->title<<" удалена\n";
            books.erase(it);
            return;
        }
    }
    
    cout << "\tКнига с ID " << id << " не найдена\n";
}


std::vector<Book> Library::loadBooks()
{
    ifstream file("books.dat", ios::binary);
    
    if (!file)
    {
        cout<<"\tФайл не найден\n";
        return {};
    }
    
    books.clear();
    int count = 0;
    file.read((char*)&count, sizeof(int));

    vector<Book> n_books;
    for (int i = 0; i < count; i++)
    {
        std::string title = saver.readStr(file);
        std::string genre = saver.readStr(file);

        int id = 0;
        int author_id = 0;
        int pages = 0;
        Data pub_year;
        file.read((char*)&id, sizeof(int));
        file.read((char*)&author_id, sizeof(int));
        file.read((char*)&pages, sizeof(int));
        file.read((char*)&pub_year, sizeof(Data));

        Book n_book(id, title, genre, pages, author_id);
        n_books.push_back(n_book);
    }
    
    file.close();
    return n_books;
}

std::vector<Author> Library::loadAuthors()
{
    ifstream file("authors.dat", ios::binary);

    if (!file)
    {
        cout<<"\tФайл не найден\n";
        return {};
    }
    
    authors.clear();
    int count = 0;
    file.read((char*)&count, sizeof(int));

    vector<Author> n_authors;
    for (int i = 0; i < count; i++)
    {
        std::string name = saver.readStr(file);
        std::string country = saver.readStr(file);

        int id = 0;
        Data birth_data;
        file.read((char*)&id, sizeof(int));
        file.read((char*)&birth_data, sizeof(Data));

        Author n_author(id, name, country, birth_data);
        n_author.id = id;
        n_authors.push_back(n_author);
    }
    
    file.close();
    return n_authors;
}

void Library::saveBook()
{
    ofstream file("books.dat", ios::binary);

    int size = books.size();
    file.write((char*)&size, sizeof(int));
    for (auto& book : books)
    {
        saver.saveStr(file, book.title);
        saver.saveStr(file, book.genre);
        
        file.write((char*)&book.id, sizeof(int));
        file.write((char*)&book.author_id, sizeof(int));
        file.write((char*)&book.pages, sizeof(int));
        file.write((char*)&book.publication_year, sizeof(Data));
    }
    file.close();
}

void Library::saveAuthor()
{
    ofstream file("authors.dat", ios::binary);

    int size = authors.size();
    file.write((char*)&size, sizeof(int));
    for (auto& author : authors)
    {
        saver.saveStr(file, author.name);
        saver.saveStr(file, author.country);

        file.write((char*)&author.id, sizeof(int));
        file.write((char*)&author.birth_data, sizeof(Data));
    }

    file.close();
}

void Library::sortBooksByYear() {
    std::sort(books.begin(), books.end(),
        [](const Book& a, const Book& b) {
            return a.publication_year.year < b.publication_year.year;
        });

    std::cout << "\tКниги отсортированы по году издания\n";
}

void Library::saveAll()
{
    saveAuthor();  
    saveBook();
}

void Library::loadAll()
{
    authors = loadAuthors();
    books = loadBooks();
    next_book_id = books.size() + 1;
    next_author_id = authors.size() + 1;
}
