#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    var a;
    std::cin>>a;
    //a *= 2;
    if(a.type == 3) std::cout<<"type: "<<a.type<<"\nsize: "<<a.size()<<"\nvalue: "<<a;
    else std::cout<<"type: "<<a.type<<"\nvalue: "<<a;

    int g;
    std::cin>>g;
}