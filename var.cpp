#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    var a = {"hd", 5.7, 2, {5, 2}, "hello", 5.3, 'y'};
    /*var a = {'\0', "hello", 67854.7, {5, "thh", {3, 21}}};
    var b = {3, 8, "tjur", 6.5};*/
    std::cout<<a[3][1];


}
