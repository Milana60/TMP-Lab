#include <iostream>
#include "MathLib.h"

int main()
{
    int a, b;

    std::cout <<"Enter two numbers:";
    std::cin >> a >> b;

    int result=add(a, b);

    std::cout <<"Result:" << result << std::endl;

    return 0;

}