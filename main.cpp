#include <iostream>
#include <string>
#include "Library.h"

template<typename T>
T Input(const std::string &promt);
void Header();
int main(){
    Library lib;

    int choice;
    while (choice != 0)
    {
        Header();

        choice = Input<int>("\nВаш выбор: ");
        switch (choice)
        {
            case 1: lib.viewAll(); break;
            case 2:
            {
                std::string title = Input<std::string>("Введите название: ");
                std::string genre = Input<std::string>("Введите жанр: ");
                int pages = Input<int>("Введите кол-во страниц: ");
                int author_id = Input<int>("Введите ID автора: ");

                lib.addBook(title, genre, pages, author_id);
                break;
            }
            case 3:
            {
                std::string name = Input<std::string>("Введите имя: ");
                std::string country = Input<std::string>("Введите страну: ");

                int day = Input<int>("Введите день: ");
                int month = Input<int>("Введите месяц: ");
                int year = Input<int>("Введите год: ");
                Data birth = Data(day, month, year);

                lib.addAuthor(name, country, birth);
                break;
            }
            case 4:
            {
                int id = Input<int>("Введите ID автора: ");
                
                lib.printAuthor(id);
                break;
            }
            case 5:
            {
                int id = Input<int>("Введите ID книги: ");
                
                lib.printBook(id);
                break;
            }
            case 6:
            {
                int id = Input<int>("Введите ID автора: ");

                lib.editAuthor(id);
                break;
            }
            case 7:
            {
                int id = Input<int>("Введите ID книги: ");
                
                lib.editBook(id);
                break;
            }
            case 8:
            {
                int id = Input<int>("Введите ID автора: ");

                lib.removeAuthor(id);
                break;
            }
            case 9:
            {
                int id = Input<int>("Введите ID книги: ");
                
                lib.removeBook(id);
                break;
            }
            case 10: 
            {
                lib.loadAll();
                lib.viewAll();
                break;
            }
            case 0: 
            {
                std::cout<<"Выходим...";
                lib.saveAll();
                break;
            }
            default: std::cout<<"Такой опции нет"; break;
        }
    }
    
}

void Header(){
    std::string line = std::string(18, '=');
    std::cout<<'\n'<<line<<"БИБЛИОТЕКА"<<line;
    std::cout<<"\n1. Вывести данные";
    std::cout<<"\n2. Добавить книгу";
    std::cout<<"\n3. Добавить автора";
    std::cout<<"\n4. Найти автора";
    std::cout<<"\n5. Найти книгу";
    std::cout<<"\n6. Редактировать автора";
    std::cout<<"\n7. Редактировать книгу";
    std::cout<<"\n8. Удалить автора";
    std::cout<<"\n9. Удалить книгу";
    std::cout<<"\n10. Загрузить";
    std::cout<<"\n0. Сохранить и выйти";
    std::cout<<'\n'<<std::string(46, '=');
}

template<typename T>
T Input(const std::string &promt)
{
    T value;
    std::cout<<promt;
    std::cin>>value;
    std::cin.ignore(1000, '\n');
    return value;
}