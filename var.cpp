#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    
    var a;
    var b;
    a = 7;
    b = 6.4f;
    b++;
    b++;
    a++;
    a = 3.3f;
    //++a.vars.i;

    std::cout<<(a + b).vars.f;

    int g;
    std::cin>>g;
}