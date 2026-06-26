#include "Saver.h"
#include "string.h"

char *Saver::toChar(const std::string &text)
{
    int len = text.length();

    char* str = new char[len + 1];
    strcpy(str, text.c_str());
    return str;
}

void Saver::saveStr(std::ofstream &f, std::string &content)
{
    char* ch = toChar(content);
    int len = strlen(ch);
    f.write((char*)&len, sizeof(int));
    f.write(ch, len);
    delete[] ch;
}

std::string Saver::readStr(std::ifstream &f)
{
    int len = 0;
    f.read((char*)&len, sizeof(int));
    char* buffer = new char[len + 1];
    buffer[len] = '\0';
    f.read(buffer, len);

    std::string str(buffer);
    delete[] buffer;
    return str;
}
