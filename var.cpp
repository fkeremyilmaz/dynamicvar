#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    var a, b("fd");
    a = 'g';
    b = "fjr";
    var c = "feew" + b;
    //c = c * 0;
    0 * c;
    b.type = 4;
    std::cout<<c;
    int g;
    std::cin>>g;
}