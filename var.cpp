#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    bool f;
    var a;
    var b;
    var c;
    a = 'a';
    a = a + 4.8f;
    b = 3;
    c = 2.7f;

    std::cout<<(c * a * b).vars.f;

    int g;
    std::cin>>g;
}