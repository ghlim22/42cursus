#include <iostream>
#include <string>

int main(void)
{
    std::string str00("HI THIS IS BRAIN");
    std::string *stringPTR = &str00;
    std::string &stringREF = str00;

    std::cout << "The memory address of the string variable: "
              << (void *)&str00
              << std::endl;
    std::cout << "The memory address held by stringPTR: "
              << (void *)stringPTR
              << std::endl;
    std::cout << "The memory address held by stringREF: "
              << (void *)&stringREF
              <<std::endl;

    std::cout << "The value of the string variable: "
              << str00
              << std::endl;
    std::cout << "The value pointed by stringPTR: "
              << *stringPTR
              << std::endl;
    std::cout << "The value pointed by stringREF: "
              << stringREF
              << std::endl;
    
    return 0;
}