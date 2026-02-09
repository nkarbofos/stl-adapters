#include <iostream>
#include <map>
#include <string>
#include "lib/adapter.h"

int main()
{

    std::map<std::string, int> v;
    v["aa"] = 1;
    v["bb"] = 2;
    v["cc"] = 3;
    v["dd"] = 4;
    v["ee"] = 5;

    for(std::string i : v | keys())
        std::cout << i << " ";
}