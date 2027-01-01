#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    //var a = {"hd", 5.7, 2, {5, 2}, "hello", 5.3, 'y'};
    var a = {'\0', "hello", 67854.7, {5, "thh", {3, 21}}};
    //std::cout<<a;
    char b = '\0';
    std::cout<<a;
    //std::cout<<a.vars.arr[0].vars.arr[1];

    //std::cin>>a;
    //a *= 2;
    //if(a.type == 3) std::cout<<"type: "<<a.type<<"\nsize: "<<a.size()<<"\nvalue: "<<a;
    //else std::cout<<"type: "<<a.type<<"\nvalue: "<<a;
    //for(int i = 0; i < 6; ++i) std::cout<<a.vars.arr[i].type<<' ';
    int g;
    std::cin>>g;
}
