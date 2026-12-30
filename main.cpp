#include <iostream>
#include "dynamicvar.hpp"
int main()
{
    //Declaration
    var a;
    var b = 10;
    var c = 2.53;
    var d = 'y';
    var e = "hello world";
    var f = e;

    //Operator=
    a = 0.2;
    b = 3;
    c = a;
    d = b = 'g';
    e = "fully dynamic variables";

    //Arithmetic operations
    b = 2 + a; // 2.2
    c = d + b - a;  // 'g' is 103 in ASCII, therefore 103 + 2.2 - 0.2 = 105

    e = c % 2; // 105 % 2 = 1
    b /= 2; // 2.2 / 2 = 1.1
    b += 5; // 1.1 + 5 = 6.1
    d = "Strings cause errors";
    b = "wd" + "s"; // Throws a runtime error
    //

    std::cout<<b;

    int g;
    std::cin>>g;
}