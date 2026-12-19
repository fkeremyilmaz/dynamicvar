#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    var a;
    a = "hello world";
    a = a + "s";
    std::cout<<a;
    int g;
    std::cin>>g;
}