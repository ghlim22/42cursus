#include <cstdio>
#include <iostream>
#include <string>
#include <unistd.h>
#include "Contact.hpp"
#include "PhoneBook.hpp"

int main(void)
{
    std::string userInput;
    ft::PhoneBook myPhoneBook;

    do
    {
        std::cout << "Enter a command >> ";
        std::getline(std::cin, userInput);
        if (std::cin.eof())
        {
            std::cin.clear();
            clearerr(stdin);
            std::cout << std::endl;
            continue;
        }
        ft::PhoneBook::trim(userInput);
        if (userInput == "EXIT")
            break;
        else if (userInput == "ADD")
            myPhoneBook.AddContact();
        else if (userInput == "SEARCH")
            myPhoneBook.Search();
    } while (true);

    return 0;
}