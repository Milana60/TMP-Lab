#include <iostream>
#include <cmath>
#include "MathLib.h"

int main()
{
    int choice;
    int a, b;

    do
    {
       std::cout <<"\n==== CALCULATOR ====" <<std::endl; 
       std::cout <<"1 - Addition" << std::endl;
       std::cout <<"2 - Subtraction" << std::endl;
       std::cout <<"3 - Multiplication" << std::endl;
       std::cout <<"4 - Devision" << std::endl;
       std::cout <<"5 - Remainder" << std::endl;
       std::cout <<"0 - Exit" << std::endl;

       std::cout <<"Choose operation:";
       std::cin >> choice;

       if(choice==0)
       {
        std::cout <<"Program finished." << std::endl;
        break;
       }

       if(choice < 1 || choice > 5)
       {
        std::cout <<"Invalid choice!" <<std::endl;
        continue;
       }

       std::cout <<"Enter two numbers:";
       std::cin >> a >> b;

       switch(choice)
       {
        case 1:
            std::cout <<"Result:" << add(a, b) << std::endl;
            break;
        
        case 2:
            std::cout <<"Result:" << subtract(a, b) << std::endl;
            break;
        
        case 3:
            std::cout <<"Result:" << multiply(a, b) << std::endl;
            break;

        case 4:
        {
            double result=divide(a, b);

            if(std::isnan(result))
                std::cout <<"Error:division by zero!" << std::endl;
            else
                std::cout <<"Result:" << result << std::endl;

            break;
        }

        case 5:
            if(b==0)
                std::cout <<"Error: division by zero!" << std::endl;
            else
                std::cout <<"Result: " << remainder_int(a, b) << std::endl;

        break;
       }
    } 
    while(true);

    return 0; 
}