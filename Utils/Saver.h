#pragma once

#include <iostream>
#include <fstream>
#include <string>

class Saver
{
private:
    char* toChar(const std::string &text);

public:
    void saveStr(std::ofstream &f, std::string &content);
    std::string readStr(std::ifstream &f);
};
